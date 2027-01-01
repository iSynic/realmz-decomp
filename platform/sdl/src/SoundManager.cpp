#include "ToolboxState.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace {

SDL_AudioDeviceID g_sfx_dev = 0;
short g_sound_vol = 5; /* 0..7 */
std::mutex g_sfx_mtx;

struct ActiveVoice {
    SndChannelPtr chan = nullptr;
    SDL_AudioStream* stream = nullptr;
};

std::vector<ActiveVoice> g_active_voices;
std::unordered_map<Handle, std::shared_ptr<DecodedSound>> g_snd_cache;
std::vector<std::unique_ptr<SndChannel>> g_owned_channels;

void ensure_audio_device() {
    if (g_sfx_dev != 0) return;
    g_sfx_dev = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (g_sfx_dev == 0) {
        std::fprintf(stderr, "[SoundMgr] SDL_OpenAudioDevice failed: %s\n", SDL_GetError());
    }
}

float gain_for_vol(short vol) {
    int v = std::clamp<int>(vol, 0, 7);
    return static_cast<float>(v) / 7.0f;
}

void reap_finished_voices_locked() {
    auto it = g_active_voices.begin();
    while (it != g_active_voices.end()) {
        if (!it->stream || SDL_GetAudioStreamAvailable(it->stream) == 0) {
            if (it->stream) SDL_DestroyAudioStream(it->stream);
            it = g_active_voices.erase(it);
        } else {
            ++it;
        }
    }
}

} // namespace

void Sound_OnHandleDisposed(Handle h) {
    if (!h) return;
    std::lock_guard<std::mutex> lk(g_sfx_mtx);
    g_snd_cache.erase(h);
}

void Sound_Shutdown() {
    std::lock_guard<std::mutex> lk(g_sfx_mtx);
    for (auto& v : g_active_voices) {
        if (v.stream) SDL_DestroyAudioStream(v.stream);
    }
    g_active_voices.clear();
    g_owned_channels.clear();
    g_snd_cache.clear();
    if (g_sfx_dev != 0) {
        SDL_CloseAudioDevice(g_sfx_dev);
        g_sfx_dev = 0;
    }
}

extern "C" {

OSErr SndNewChannel(SndChannelPtr* chan, short, SInt32, void*) {
    if (!chan) return paramErr;
    ensure_audio_device();

    auto ch = std::make_unique<SndChannel>();
    std::memset(ch.get(), 0, sizeof(SndChannel));
    ch->qLength = 128;

    SndChannelPtr raw = ch.get();
    {
        std::lock_guard<std::mutex> lk(g_sfx_mtx);
        g_owned_channels.push_back(std::move(ch));
    }
    *chan = raw;
    return noErr;
}

OSErr SndDoImmediate(SndChannelPtr chan, const SndCommand* cmd) {
    if (!chan || !cmd) return badChannel;
    if (cmd->cmd == quietCmd || cmd->cmd == flushCmd) {
        std::lock_guard<std::mutex> lk(g_sfx_mtx);
        auto it = g_active_voices.begin();
        while (it != g_active_voices.end()) {
            if (it->chan == chan) {
                if (it->stream) {
                    SDL_ClearAudioStream(it->stream);
                    SDL_DestroyAudioStream(it->stream);
                }
                it = g_active_voices.erase(it);
            } else {
                ++it;
            }
        }
    }
    return noErr;
}

OSErr SndPlay(SndChannelPtr chan, Handle sndHdl, Boolean async) {
    if (!sndHdl || !*sndHdl) return resProblem;
    ensure_audio_device();
    if (g_sfx_dev == 0) return noErr;

    std::shared_ptr<DecodedSound> snd;
    {
        std::lock_guard<std::mutex> lk(g_sfx_mtx);
        reap_finished_voices_locked();
        auto cit = g_snd_cache.find(sndHdl);
        if (cit != g_snd_cache.end()) {
            snd = cit->second;
        }
    }
    if (!snd) {
        auto dec = std::make_shared<DecodedSound>();
        size_t sz = Mem_GetHandleSize(sndHdl);
        if (DecodeSound(reinterpret_cast<const uint8_t*>(*sndHdl), sz, *dec) && !dec->pcm_s16.empty()) {
            /* Linearly interpolate to 48000 Hz stereo S16 (matching Classic Mac & modern Realmz,
             * avoiding SDL3's steep low-pass Sinc resampler that muffles low-rate 8-bit SFX!) */
            constexpr uint32_t kOutRate = 48000;
            int in_ch = std::clamp<int>(dec->channels, 1, 2);
            size_t in_frames = dec->pcm_s16.size() / static_cast<size_t>(in_ch);
            if (in_frames > 0 && dec->sample_rate > 0) {
                double ratio = static_cast<double>(dec->sample_rate) / static_cast<double>(kOutRate);
                size_t out_frames = std::max<size_t>(1, static_cast<size_t>(
                    static_cast<double>(in_frames) * static_cast<double>(kOutRate) / static_cast<double>(dec->sample_rate)));
                std::vector<int16_t> resampled(out_frames * 2);
                for (size_t i = 0; i < out_frames; i++) {
                    double src_pos = static_cast<double>(i) * ratio;
                    size_t idx0 = static_cast<size_t>(src_pos);
                    if (idx0 >= in_frames) idx0 = in_frames - 1;
                    size_t idx1 = std::min(idx0 + 1, in_frames - 1);
                    double frac = src_pos - static_cast<double>(idx0);
                    float l0 = static_cast<float>(dec->pcm_s16[idx0 * in_ch]);
                    float l1 = static_cast<float>(dec->pcm_s16[idx1 * in_ch]);
                    float r0 = (in_ch == 2) ? static_cast<float>(dec->pcm_s16[idx0 * 2 + 1]) : l0;
                    float r1 = (in_ch == 2) ? static_cast<float>(dec->pcm_s16[idx1 * 2 + 1]) : l1;
                    resampled[i * 2 + 0] = static_cast<int16_t>(std::clamp(l0 + (l1 - l0) * frac, -32768.0, 32767.0));
                    resampled[i * 2 + 1] = static_cast<int16_t>(std::clamp(r0 + (r1 - r0) * frac, -32768.0, 32767.0));
                }
                dec->pcm_s16 = std::move(resampled);
                dec->channels = 2;
                dec->sample_rate = kOutRate;
            }
            std::lock_guard<std::mutex> lk(g_sfx_mtx);
            g_snd_cache[sndHdl] = dec;
            snd = dec;
        }
    }
    if (!snd || snd->pcm_s16.empty()) return noErr;

    /* Create a dedicated stream with exact native sample rate & channels; dst_spec=nullptr
     * lets SDL_BindAudioStream adapt cleanly to the device's native format/rate! */
    SDL_AudioSpec src_spec{SDL_AUDIO_S16, static_cast<int>(snd->channels), static_cast<int>(snd->sample_rate)};
    SDL_AudioStream* stream = SDL_CreateAudioStream(&src_spec, nullptr);
    if (!stream) return noErr;

    SDL_SetAudioStreamGain(stream, gain_for_vol(g_sound_vol));
    if (!SDL_BindAudioStream(g_sfx_dev, stream)) {
        SDL_DestroyAudioStream(stream);
        return noErr;
    }

    SDL_PutAudioStreamData(stream, snd->pcm_s16.data(),
                           static_cast<int>(snd->pcm_s16.size() * sizeof(int16_t)));
    SDL_FlushAudioStream(stream);

    if (!async) {
        uint64_t deadline = SDL_GetTicks() + 4000;
        while (SDL_GetAudioStreamAvailable(stream) > 0 && SDL_GetTicks() < deadline && !Event_ShouldQuit()) {
            Event_PumpSDL(8);
            WM_Present();
        }
        SDL_DestroyAudioStream(stream);
    } else {
        std::lock_guard<std::mutex> lk(g_sfx_mtx);
        /* Cap simultaneous voices to prevent runaway resource use */
        while (g_active_voices.size() >= 16) {
            if (g_active_voices.front().stream) SDL_DestroyAudioStream(g_active_voices.front().stream);
            g_active_voices.erase(g_active_voices.begin());
        }
        g_active_voices.push_back({chan, stream});
    }
    return noErr;
}

void realmz_GetSoundVol(short* level) {
    if (level) *level = g_sound_vol;
}

void realmz_SetSoundVol(short level) {
    g_sound_vol = static_cast<short>(std::clamp<int>(level, 0, 7));
    float g = gain_for_vol(g_sound_vol);
    std::lock_guard<std::mutex> lk(g_sfx_mtx);
    for (auto& v : g_active_voices) {
        if (v.stream) SDL_SetAudioStreamGain(v.stream, g);
    }
}

void SetSoundVol_glue(short level) {
    realmz_SetSoundVol(level);
}

} // extern "C"
