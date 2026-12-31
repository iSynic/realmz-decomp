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

/* Standard ProTracker 36-note period table (C-1..B-3, Amiga finetune 0) */
static const uint16_t kPTPeriods[36] = {
    856,808,762,720,678,640,604,570,538,508,480,453,
    428,404,381,360,339,320,302,285,269,254,240,226,
    214,202,190,180,170,160,151,143,135,127,120,113
};

/*
 * Convert a 4-channel PlayerPRO MADG (MADfg) file (e.g. Realmz's "Outdoor Music")
 * into a standard ProTracker M.K. MOD in memory so libxmp plays it natively!
 */
bool convert_madg_to_mod(const std::vector<uint8_t>& in, std::vector<uint8_t>& out) {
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
        uint16_t loop_beg;
        uint16_t loop_len;
        uint8_t amp;
        int8_t rel_note;
    };
    MadgSample samples[64]{};
    for (int i = 0; i < 64; i++) {
        r.read_bytes(samples[i].name, 32);
        samples[i].size = r.u32b();
        samples[i].fine = r.u8();
        samples[i].vol = r.u8();
        samples[i].loop_beg = r.u16b();
        samples[i].loop_len = r.u16b();
        samples[i].amp = r.u8();
        samples[i].rel_note = r.s8();
        r.skip(8);
    }

    uint8_t num_pat = r.u8();
    uint8_t num_orders = r.u8();
    uint8_t orders[128];
    r.read_bytes(orders, 128);
    uint8_t num_chn = r.u8();
    r.u8(); /* pad */

    if (num_pat == 0 || num_pat > 128 || num_chn < 1 || num_chn > 8) return false;
    if (num_orders == 0 || num_orders > 128) num_orders = 1;

    /* Build ProTracker MOD (31 samples, M.K. for 4ch or 8CHN for 5..8ch) */
    int out_ch = (num_chn <= 4) ? 4 : 8;
    ByteWriter w;
    w.write(title, 20);

    for (int i = 0; i < 31; i++) {
        w.write(samples[i].name, 22);
        uint16_t len_words = static_cast<uint16_t>(std::min<uint32_t>(0xFFFFu, samples[i].size / 2));
        uint16_t lb = samples[i].loop_beg;
        uint16_t ll = samples[i].loop_len;
        if (ll < 1) ll = 1;
        if (static_cast<uint32_t>(lb) + ll > len_words && len_words > 0) {
            lb = 0;
            ll = 1;
        }
        w.u16b(len_words);
        w.u8(samples[i].fine & 0x0Fu);
        w.u8(std::min<uint8_t>(64, samples[i].vol));
        w.u16b(lb);
        w.u16b(ll);
    }

    w.u8(num_orders);
    w.u8(127); /* restart byte */
    w.write(orders, 128);
    if (out_ch == 4) w.write("M.K.", 4);
    else w.write("8CHN", 4);

    /* Patterns: MADG stores 36-byte header + 64 * num_chn * 4 bytes */
    for (int p = 0; p < num_pat; p++) {
        if (r.remaining() < 36) return false;
        uint32_t rows = r.u32b();
        r.skip(32); /* compMode + name + unused */
        if (rows == 0 || rows > 256) rows = 64;

        std::vector<uint8_t> mod_pat(64 * out_ch * 4, 0);
        for (uint32_t row = 0; row < rows; row++) {
            for (int ch = 0; ch < num_chn; ch++) {
                uint8_t ins = r.u8();
                uint8_t note = r.u8();
                uint8_t cmd = r.u8();
                uint8_t arg = r.u8();
                if (row >= 64 || ch >= out_ch) continue;

                uint16_t period = 0;
                if (note != 0 && note != 0xFF && note != 0xFE) {
                    /* PlayerPRO note index: C-1 = 12..B-3 = 47 (note 0x2E = 46 -> idx 34) */
                    int idx = static_cast<int>(note) - 12;
                    if (idx < 0) idx = 0;
                    if (idx > 35) idx = 35;
                    period = kPTPeriods[idx];
                }
                if (ins > 31) ins = 0;
                uint8_t* cell = mod_pat.data() + (row * out_ch + ch) * 4;
                cell[0] = (ins & 0xF0u) | static_cast<uint8_t>((period >> 8) & 0x0Fu);
                cell[1] = static_cast<uint8_t>(period & 0xFFu);
                cell[2] = static_cast<uint8_t>(((ins & 0x0Fu) << 4) | (cmd & 0x0Fu));
                cell[3] = arg;
            }
        }
        w.write(mod_pat.data(), mod_pat.size());
    }

    /* Sample PCM data: MADG stores samples 0..63 sequentially; copy first 31 (even length) */
    for (int i = 0; i < 64; i++) {
        uint32_t sz = samples[i].size;
        if (sz == 0) continue;
        size_t avail = std::min<size_t>(sz, r.remaining());
        const uint8_t* pcm = r.ptr();
        r.skip(avail);
        if (i < 31) {
            size_t even_sz = static_cast<size_t>(std::min<uint32_t>(0xFFFFu, sz / 2)) * 2;
            size_t copy_n = std::min(avail, even_sz);
            if (copy_n > 0) w.write(pcm, copy_n);
            if (copy_n < even_sz) w.zeros(even_sz - copy_n);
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
                /* Apply live VolGlobal (0..64) scaling */
                long vg = std::clamp<long>(drv->public_rec.VolGlobal, 0, 64);
                if (vg < 64) {
                    int n_samples = chunk_bytes / 2;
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
        bool conv = convert_madg_to_mod(raw, out);
        std::fprintf(stderr, "[Music] Converted MADG '%s' (%zu B -> %zu B MOD): %s\n",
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
        drv->stream = SDL_CreateAudioStream(&spec, &spec);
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
