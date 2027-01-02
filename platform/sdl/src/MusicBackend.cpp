#include "ToolboxState.hpp"
#include "PlayerPRO5.h"

#include <SDL3/SDL.h>
#include <xmp.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

static void write_u16le(ByteWriter& w, uint16_t v) {
    w.u8(static_cast<uint8_t>(v & 0xFF));
    w.u8(static_cast<uint8_t>((v >> 8) & 0xFF));
}
static void write_u32le(ByteWriter& w, uint32_t v) {
    w.u8(static_cast<uint8_t>(v & 0xFF));
    w.u8(static_cast<uint8_t>((v >> 8) & 0xFF));
    w.u8(static_cast<uint8_t>((v >> 16) & 0xFF));
    w.u8(static_cast<uint8_t>((v >> 24) & 0xFF));
}

/*
 * Convert a PlayerPRO MADG (MADfg) file (e.g. Realmz's "Outdoor Music") into
 * a FastTracker 2 Extended Module (XM 1.04) in memory so libxmp plays all 96
 * PlayerPRO notes (0..95, C-0..B-7) at exact original pitch with zero clamping!
 */
bool convert_madg_to_xm(const std::vector<uint8_t>& in, std::vector<uint8_t>& out) {
    if (in.size() < 3496) return false;
    if (std::memcmp(in.data(), "MADG", 4) != 0) return false;

    ByteReader r(in.data(), in.size());
    r.skip(4);
    char title[32];
    r.read_bytes(title, 32);

    struct MadgSample {
        char name[32];
        uint32_t size;
        uint8_t fine;
        uint8_t vol;
        uint32_t loop_beg;
        uint32_t loop_len;
        uint8_t amp;
    };
    MadgSample samples[64]{};
    int last_inst = 0;
    for (int i = 0; i < 64; i++) {
        r.read_bytes(samples[i].name, 32);
        samples[i].size = r.u32b();
        samples[i].fine = r.u8();
        samples[i].vol = r.u8();
        r.skip(4); /* unused/legacy fields at +38..+41 */
        samples[i].amp = r.u8(); /* +42 */
        r.u8();    /* +43 */
        samples[i].loop_beg = r.u32b(); /* +44..+47 */
        samples[i].loop_len = r.u32b(); /* +48..+51 */
        if (samples[i].size > 0) last_inst = i + 1;
    }
    if (last_inst == 0) return false;

    uint8_t num_pat = r.u8();
    uint8_t num_orders = r.u8();
    uint8_t orders[128];
    r.read_bytes(orders, 128);
    uint8_t num_chn = r.u8();
    r.u8(); /* pad */

    if (num_pat == 0 || num_pat > 128 || num_chn < 1 || num_chn > 32) return false;
    if (num_orders == 0 || num_orders > 128) num_orders = 1;

    /* Read all patterns first (so we know exact byte offset of sample PCM data) */
    struct MadgPat {
        uint16_t rows;
        std::vector<uint8_t> cells; /* rows * num_chn * 4 */
    };
    std::vector<MadgPat> pats(num_pat);
    for (int p = 0; p < num_pat; p++) {
        if (r.remaining() < 36) return false;
        uint32_t rows = r.u32b();
        r.skip(32); /* compMode + name + unused */
        if (rows == 0 || rows > 256) rows = 64;
        pats[p].rows = static_cast<uint16_t>(rows);
        size_t pbytes = static_cast<size_t>(rows) * num_chn * 4;
        pats[p].cells.resize(pbytes, 0);
        r.read_bytes(pats[p].cells.data(), pbytes);
    }

    /* Read raw signed 8-bit PCM for all 64 samples */
    std::vector<std::vector<uint8_t>> smp_pcm(64);
    for (int i = 0; i < 64; i++) {
        uint32_t sz = samples[i].size;
        if (sz == 0) continue;
        size_t avail = std::min<size_t>(sz, r.remaining());
        smp_pcm[i].assign(r.ptr(), r.ptr() + avail);
        r.skip(avail);
    }

    /* Emit XM 1.04 header (60 + 276 = 336 bytes) */
    ByteWriter w;
    w.write("Extended Module: ", 17);
    w.write(title, 20);
    w.u8(0x1A);
    w.write("Realmz MADG->XM     ", 20);
    write_u16le(w, 0x0104);
    write_u32le(w, 276);
    write_u16le(w, num_orders);
    write_u16le(w, 0); /* restart pos */
    write_u16le(w, num_chn);
    write_u16le(w, num_pat);
    write_u16le(w, static_cast<uint16_t>(last_inst));
    write_u16le(w, 0); /* Amiga frequency table (matches PlayerPRO GetPeriod) */
    write_u16le(w, 6); /* default speed */
    write_u16le(w, 125); /* default BPM */
    w.write(orders, 128);
    w.zeros(128);

    /* Emit patterns (uncompressed 5-byte XM cells) */
    for (int p = 0; p < num_pat; p++) {
        uint16_t rows = pats[p].rows;
        uint16_t packed_sz = static_cast<uint16_t>(rows * num_chn * 5);
        write_u32le(w, 9); /* pattern header length */
        w.u8(0);           /* packing type */
        write_u16le(w, rows);
        write_u16le(w, packed_sz);

        const uint8_t* base = pats[p].cells.data();
        for (uint16_t row = 0; row < rows; row++) {
            for (int ch = 0; ch < num_chn; ch++) {
                /* MADG stores pattern commands column-major: track * rows + row! */
                const uint8_t* src = base + (static_cast<size_t>(ch) * rows + row) * 4;
                uint8_t ins = src[0];
                uint8_t note = src[1];
                uint8_t cmd = src[2];
                uint8_t arg = src[3];

                uint8_t xm_note = 0;
                if (note == 0xFE) {
                    xm_note = 97; /* key-off */
                } else if (note != 0 && note != 0xFF) {
                    /* Exact MADfg Plug formula (CODE 1000 @ 0x53A: addi.w #22, d0):
                     * MADH note = MADG note + 22 (48 = C-4 = 8363 Hz), XM note = MADH + 1 = MADG + 23! */
                    int n = static_cast<int>(note) + 23;
                    xm_note = static_cast<uint8_t>(std::clamp(n, 1, 96));
                }
                if (ins > last_inst) ins = 0;
                w.u8(xm_note);
                w.u8(ins);
                w.u8(0); /* volume column unused */
                w.u8(cmd & 0x0Fu);
                w.u8(arg);
            }
        }
    }

    /* Emit instruments 1..last_inst */
    for (int i = 0; i < last_inst; i++) {
        if (samples[i].size == 0 || smp_pcm[i].empty()) {
            write_u32le(w, 29);
            w.write(samples[i].name, 22);
            w.u8(0);
            write_u16le(w, 0);
            continue;
        }
        write_u32le(w, 263); /* instrument header with 1 sample */
        w.write(samples[i].name, 22);
        w.u8(0);
        write_u16le(w, 1);   /* num_samples */
        write_u32le(w, 40);  /* sample header size */
        w.zeros(96 + 48 + 48 + 14 + 2 + 22); /* keymap, envelopes, vibrato, volfade, reserved */

        uint32_t sz = static_cast<uint32_t>(smp_pcm[i].size());
        uint32_t lb = samples[i].loop_beg;
        uint32_t ll = samples[i].loop_len;
        bool has_loop = (ll > 2 && lb <= sz && ll <= sz - lb);
        if (!has_loop) { lb = 0; ll = 0; }

        /* Convert 4-bit ProTracker finetune (0..7, 8..15 -> -8..-1) to XM -128..127 */
        int ft = samples[i].fine & 0x0F;
        if (ft >= 8) ft -= 16;
        int8_t xm_fine = static_cast<int8_t>(ft * 16);

        write_u32le(w, sz);
        write_u32le(w, lb);
        write_u32le(w, ll);
        w.u8(std::min<uint8_t>(64, samples[i].vol));
        w.u8(static_cast<uint8_t>(xm_fine));
        w.u8(has_loop ? 1 : 0); /* 8-bit, optional forward loop */
        w.u8(128);              /* center pan */
        w.u8(0);                /* relNote = 0 (matches MADfg Plug clr.b 16(a0)) */
        w.u8(0);
        w.write(samples[i].name, 22);

        /* Delta-encode signed 8-bit PCM for XM */
        int8_t prev = 0;
        for (uint8_t raw_b : smp_pcm[i]) {
            int8_t cur = static_cast<int8_t>(raw_b);
            w.u8(static_cast<uint8_t>(cur - prev));
            prev = cur;
        }
    }

    out = std::move(w.buf);
    return true;
}

struct MusicObj {
    MADMusic public_rec{};
    std::vector<uint8_t> module_bytes;
};

struct DriverState {
    MADDriverRec public_rec{};
    std::mutex mtx;
    xmp_context ctx = nullptr;
    SDL_AudioDeviceID dev = 0;
    SDL_AudioStream* stream = nullptr;
    bool loaded = false;
    bool playing = false;
    int total_ms = 0;
    int cur_ms = 0;
    int sample_rate = 44100;
    int16_t mix_buf[2048]{};
};

DriverState* g_driver = nullptr;
std::unordered_map<MADMusic*, std::unique_ptr<MusicObj>> g_music_objs;

void SDLCALL music_audio_cb(void* userdata, SDL_AudioStream* stream, int additional_amount, int) {
    auto* drv = static_cast<DriverState*>(userdata);
    if (!drv || additional_amount <= 0) return;

    std::lock_guard<std::mutex> lk(drv->mtx);
    int bytes_needed = additional_amount;
    while (bytes_needed > 0) {
        int chunk_bytes = std::min<int>(bytes_needed, static_cast<int>(sizeof(drv->mix_buf)));
        chunk_bytes &= ~3; /* stereo 16-bit frame alignment */
        if (chunk_bytes <= 0) break;

        if (drv->playing && drv->loaded && drv->ctx) {
            int loop_count = drv->public_rec.DriverSettings.repeatMusic ? 0 : 1;
            int rc = xmp_play_buffer(drv->ctx, drv->mix_buf, chunk_bytes, loop_count);
            if (rc != 0) {
                std::memset(drv->mix_buf, 0, chunk_bytes);
            } else {
                /* Apply live VolGlobal (0..64) scaling and optional Mono downmix */
                long vg = std::clamp<long>(drv->public_rec.VolGlobal, 0, 64);
                bool mono = (drv->public_rec.DriverSettings.outPutMode == P5_OUT_MONO);
                int n_samples = chunk_bytes / 2;
                if (mono) {
                    for (int i = 0; i + 1 < n_samples; i += 2) {
                        int32_t m = (static_cast<int32_t>(drv->mix_buf[i]) + static_cast<int32_t>(drv->mix_buf[i + 1])) >> 1;
                        if (vg < 64) m = (m * vg) >> 6;
                        drv->mix_buf[i] = drv->mix_buf[i + 1] = static_cast<int16_t>(m);
                    }
                } else if (vg < 64) {
                    for (int i = 0; i < n_samples; i++) {
                        drv->mix_buf[i] = static_cast<int16_t>((static_cast<int32_t>(drv->mix_buf[i]) * vg) >> 6);
                    }
                }
                struct xmp_frame_info fi{};
                xmp_get_frame_info(drv->ctx, &fi);
                drv->total_ms = fi.total_time;
                drv->cur_ms = fi.time;
            }
        } else {
            std::memset(drv->mix_buf, 0, chunk_bytes);
        }

        SDL_PutAudioStreamData(stream, drv->mix_buf, chunk_bytes);
        bytes_needed -= chunk_bytes;
    }
}

bool load_module_bytes(const char* mac_path, std::vector<uint8_t>& out) {
    if (!mac_path || !mac_path[0]) return false;
    std::string host = VFS_ResolveReadPath(mac_path);
    if (host.empty()) return false;
    bool ok = false;
    auto raw = VFS_ReadWholeFile(host, &ok);
    if (!ok || raw.size() < 64) return false;

    if (raw.size() >= 4 && std::memcmp(raw.data(), "MADG", 4) == 0) {
        bool conv = convert_madg_to_xm(raw, out);
        std::fprintf(stderr, "[Music] Converted MADG '%s' (%zu B -> %zu B XM): %s\n",
                     mac_path, raw.size(), out.size(), conv ? "OK" : "FAIL");
        return conv;
    }
    std::fprintf(stderr, "[Music] Loaded module '%s' (%zu B)\n", mac_path, raw.size());
    out = std::move(raw);
    return true;
}

} // namespace

void Music_Shutdown() {
    if (g_driver) {
        MADDisposeDriver(&g_driver->public_rec);
    }
    g_music_objs.clear();
}

extern "C" {

void MADGetBestDriver(MADDriverSettings* s) {
    if (!s) return;
    std::memset(s, 0, sizeof(*s));
    s->numChn = 8;
    s->outPutBits = 16;
    s->outPutRate = 0xAC440000UL; /* 44100 Hz */
    s->outPutMode = P5_OUT_DELUXE;
    s->driverMode = P5_DRV_SNDMGR;
    s->repeatMusic = TRUE;
    s->Interpolation = TRUE;
}

OSErr MADInitLibrary(char*, Boolean) { return noErr; }
OSErr MADDisposeLibrary(void) { return noErr; }

OSErr MADCreateDriver(MADDriverSettings* settings, MADDriverRec** returnDriver) {
    if (!returnDriver) return P5_ERR_PARAMS;
    auto* drv = new DriverState();
    if (settings) drv->public_rec.DriverSettings = *settings;
    drv->public_rec.VolGlobal = 63;
    drv->sample_rate = 44100;
    drv->ctx = xmp_create_context();

    SDL_AudioSpec spec{SDL_AUDIO_S16, 2, drv->sample_rate};
    drv->dev = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (drv->dev != 0) {
        drv->stream = SDL_CreateAudioStream(&spec, nullptr);
        if (drv->stream) {
            SDL_SetAudioStreamGetCallback(drv->stream, music_audio_cb, drv);
            SDL_BindAudioStream(drv->dev, drv->stream);
        }
    }

    g_driver = drv;
    *returnDriver = &drv->public_rec;
    return noErr;
}

OSErr MADDisposeDriver(MADDriverRec* intDriver) {
    if (!intDriver || !g_driver || intDriver != &g_driver->public_rec) return noErr;
    DriverState* drv = g_driver;
    g_driver = nullptr;
    if (drv->stream) {
        SDL_SetAudioStreamGetCallback(drv->stream, nullptr, nullptr);
        SDL_DestroyAudioStream(drv->stream);
        drv->stream = nullptr;
    }
    if (drv->dev != 0) {
        SDL_CloseAudioDevice(drv->dev);
        drv->dev = 0;
    }
    if (drv->ctx) {
        if (drv->loaded) {
            xmp_end_player(drv->ctx);
            xmp_release_module(drv->ctx);
        }
        xmp_free_context(drv->ctx);
        drv->ctx = nullptr;
    }
    delete drv;
    return noErr;
}

OSErr MADMusicIdentifyCString(char* type, char* fName) {
    std::vector<uint8_t> mod;
    if (!load_module_bytes(fName, mod)) return P5_ERR_FORMAT;
    struct xmp_test_info ti{};
    if (xmp_test_module_from_memory(mod.data(), static_cast<long>(mod.size()), &ti) != 0) {
        return P5_ERR_FORMAT;
    }
    if (type) std::memcpy(type, "XMP ", 5);
    return noErr;
}

Boolean MADPlugAvailable(const char* type) {
    return (type && type[0] != '\0') ? TRUE : FALSE;
}

OSErr MADLoadMusicFileCString(MADMusic** theMusic, const char*, char* fName) {
    if (!theMusic) return P5_ERR_PARAMS;
    auto obj = std::make_unique<MusicObj>();
    if (!load_module_bytes(fName, obj->module_bytes)) {
        *theMusic = nullptr;
        return P5_ERR_FORMAT;
    }
    MADMusic* raw = &obj->public_rec;
    g_music_objs[raw] = std::move(obj);
    *theMusic = raw;
    return noErr;
}

OSErr MADDisposeMusic(MADMusic** theMusic) {
    if (!theMusic || !*theMusic) return noErr;
    if (g_driver && g_driver->public_rec.curMusic == *theMusic) {
        std::lock_guard<std::mutex> lk(g_driver->mtx);
        g_driver->playing = false;
        if (g_driver->loaded && g_driver->ctx) {
            xmp_end_player(g_driver->ctx);
            xmp_release_module(g_driver->ctx);
            g_driver->loaded = false;
        }
        g_driver->public_rec.curMusic = nullptr;
    }
    g_music_objs.erase(*theMusic);
    *theMusic = nullptr;
    return noErr;
}

OSErr MADAttachDriverToMusic(MADDriverRec* intDriver, MADMusic* music) {
    if (!intDriver || !g_driver || intDriver != &g_driver->public_rec) return P5_ERR_PARAMS;
    auto it = g_music_objs.find(music);
    if (it == g_music_objs.end()) return P5_ERR_NO_MUSIC;

    std::lock_guard<std::mutex> lk(g_driver->mtx);
    if (g_driver->loaded && g_driver->ctx) {
        xmp_end_player(g_driver->ctx);
        xmp_release_module(g_driver->ctx);
        g_driver->loaded = false;
    }
    if (!g_driver->ctx) return P5_ERR_MEM;

    if (xmp_load_module_from_memory(g_driver->ctx, it->second->module_bytes.data(),
                                    static_cast<long>(it->second->module_bytes.size())) != 0) {
        return P5_ERR_FORMAT;
    }
    if (xmp_start_player(g_driver->ctx, g_driver->sample_rate, 0) != 0) {
        xmp_release_module(g_driver->ctx);
        return P5_ERR_SNDMGR;
    }
    xmp_set_player(g_driver->ctx, XMP_PLAYER_INTERP, XMP_INTERP_LINEAR);
    xmp_set_player(g_driver->ctx, XMP_PLAYER_MIX, 70);

    struct xmp_frame_info fi{};
    xmp_get_frame_info(g_driver->ctx, &fi);
    g_driver->total_ms = fi.total_time;
    g_driver->cur_ms = 0;
    g_driver->loaded = true;
    g_driver->public_rec.curMusic = music;
    return noErr;
}

OSErr MADStartDriver(MADDriverRec*) { return noErr; }
OSErr MADStopDriver(MADDriverRec*) {
    if (!g_driver) return noErr;
    std::lock_guard<std::mutex> lk(g_driver->mtx);
    g_driver->playing = false;
    return noErr;
}

OSErr MADPlayMusic(MADDriverRec*) {
    if (!g_driver) return noErr;
    std::lock_guard<std::mutex> lk(g_driver->mtx);
    if (g_driver->loaded) g_driver->playing = true;
    return noErr;
}

OSErr MADStopMusic(MADDriverRec*) {
    if (!g_driver) return noErr;
    std::lock_guard<std::mutex> lk(g_driver->mtx);
    g_driver->playing = false;
    return noErr;
}

OSErr MADGetMusicStatus(MADDriverRec*, SInt32* fullTime, SInt32* curTime) {
    if (!g_driver) {
        if (fullTime) *fullTime = 0;
        if (curTime) *curTime = 0;
        return noErr;
    }
    std::lock_guard<std::mutex> lk(g_driver->mtx);
    if (fullTime) *fullTime = static_cast<SInt32>(g_driver->total_ms);
    if (curTime) *curTime = static_cast<SInt32>(g_driver->cur_ms);
    return noErr;
}

OSErr MADSetMusicStatus(MADDriverRec*, SInt32 minVal, SInt32 maxVal, SInt32 curVal) {
    if (!g_driver) return noErr;
    std::lock_guard<std::mutex> lk(g_driver->mtx);
    if (!g_driver->loaded || !g_driver->ctx || maxVal <= minVal || g_driver->total_ms <= 0) return noErr;
    double frac = static_cast<double>(curVal - minVal) / static_cast<double>(maxVal - minVal);
    int target_ms = static_cast<int>(std::clamp(frac, 0.0, 1.0) * g_driver->total_ms);
    xmp_seek_time(g_driver->ctx, target_ms);
    g_driver->cur_ms = target_ms;
    return noErr;
}

} // extern "C"
