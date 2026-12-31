#include "ToolboxState.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <memory>
#include <unordered_map>
#include <vector>

namespace {

SDL_AudioDeviceID g_sfx_dev = 0;
short g_sound_vol = 5; /* 0..7 */
std::unordered_map<SndChannelPtr, SDL_AudioStream*> g_chan_streams;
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

} // namespace

void Sound_Shutdown() {
    for (auto& [ch, stream] : g_chan_streams) {
        if (stream) SDL_DestroyAudioStream(stream);
    }
    g_chan_streams.clear();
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

    SDL_AudioSpec dst_spec{SDL_AUDIO_S16, 2, 44100};
    SDL_AudioStream* stream = SDL_CreateAudioStream(&dst_spec, &dst_spec);
    if (stream && g_sfx_dev != 0) {
        SDL_BindAudioStream(g_sfx_dev, stream);
        SDL_SetAudioStreamGain(stream, gain_for_vol(g_sound_vol));
    }

    SndChannelPtr raw = ch.get();
    g_chan_streams[raw] = stream;
    g_owned_channels.push_back(std::move(ch));
    *chan = raw;
    return noErr;
}

OSErr SndDoImmediate(SndChannelPtr chan, const SndCommand* cmd) {
    if (!chan || !cmd) return badChannel;
    auto it = g_chan_streams.find(chan);
    if (it != g_chan_streams.end() && it->second) {
        if (cmd->cmd == quietCmd || cmd->cmd == flushCmd) {
            SDL_ClearAudioStream(it->second);
        }
    }
    return noErr;
}

OSErr SndPlay(SndChannelPtr chan, Handle sndHdl, Boolean async) {
    if (!sndHdl || !*sndHdl) return resProblem;
    ensure_audio_device();

    SDL_AudioStream* stream = nullptr;
    if (chan) {
        auto it = g_chan_streams.find(chan);
        if (it != g_chan_streams.end()) stream = it->second;
    }
    if (!stream) {
        /* One-shot synchronous channel when chan == NULL */
        SDL_AudioSpec dst_spec{SDL_AUDIO_S16, 2, 44100};
        stream = SDL_CreateAudioStream(&dst_spec, &dst_spec);
        if (!stream || g_sfx_dev == 0) {
            if (stream) SDL_DestroyAudioStream(stream);
            return noErr;
        }
        SDL_BindAudioStream(g_sfx_dev, stream);
        SDL_SetAudioStreamGain(stream, gain_for_vol(g_sound_vol));
    }

    std::shared_ptr<DecodedSound> snd;
    auto cit = g_snd_cache.find(sndHdl);
    if (cit != g_snd_cache.end()) {
        snd = cit->second;
    } else {
        auto dec = std::make_shared<DecodedSound>();
        size_t sz = Mem_GetHandleSize(sndHdl);
        if (DecodeSound(reinterpret_cast<const uint8_t*>(*sndHdl), sz, *dec)) {
            g_snd_cache[sndHdl] = dec;
            snd = dec;
        }
    }

    if (snd && !snd->pcm_s16.empty()) {
        SDL_AudioSpec src_spec{SDL_AUDIO_S16, static_cast<int>(snd->channels), static_cast<int>(snd->sample_rate)};
        SDL_SetAudioStreamFormat(stream, &src_spec, nullptr);
        SDL_PutAudioStreamData(stream, snd->pcm_s16.data(),
                               static_cast<int>(snd->pcm_s16.size() * sizeof(int16_t)));
        if (!async) {
            SDL_FlushAudioStream(stream);
            uint64_t deadline = SDL_GetTicks() + 3000;
            while (SDL_GetAudioStreamAvailable(stream) > 0 && SDL_GetTicks() < deadline && !Event_ShouldQuit()) {
                Event_PumpSDL(8);
                WM_Present();
            }
        }
    }

    if (!chan) {
        SDL_DestroyAudioStream(stream);
    }
    return noErr;
}

void realmz_GetSoundVol(short* level) {
    if (level) *level = g_sound_vol;
}

void realmz_SetSoundVol(short level) {
    g_sound_vol = static_cast<short>(std::clamp<int>(level, 0, 7));
    float g = gain_for_vol(g_sound_vol);
    for (auto& [ch, stream] : g_chan_streams) {
        if (stream) SDL_SetAudioStreamGain(stream, g);
    }
}

void SetSoundVol_glue(short level) {
    realmz_SetSoundVol(level);
}

} // extern "C"
