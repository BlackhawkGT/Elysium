#include "audio/audio_output.h"

#include "audio/sound_requests.h"
#include "audio/music.h"
#include "audio/mixer.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <string>

namespace audio {

AudioOutput::~AudioOutput()
{
    close();
}

bool AudioOutput::open(std::string& error)
{
    close();
    const SDL_AudioSpec spec{SDL_AUDIO_S16, 2, kSampleRate};
    stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, this);
    if (!stream_) {
        error = std::string("Could not open the sound device: ") + SDL_GetError();
        return false;
    }
    SDL_ResumeAudioStreamDevice(stream_);
    return true;
}

void AudioOutput::close()
{
    if (stream_) {
        SDL_DestroyAudioStream(stream_);
        stream_ = nullptr;
    }
}

void AudioOutput::hold(bool held)
{
    // SDL holds the stream's lock while the device asks for sound, so the device's thread isn't mixing meanwhile
    if (stream_) {
        SDL_LockAudioStream(stream_);
    }
    held_ = held;
    mixer_.keep_game_time(held);
    if (stream_) {
        SDL_UnlockAudioStream(stream_);
    }
}

constexpr int kBlock = 256;

void AudioOutput::mix(int16_t* out, int frames)
{
    requests_.take(mixer_, music_);
    while (frames > 0) {
        const int step = music_.advance(std::min(frames, kBlock));
        mixer_.set_music_reverb_voices(music_.reverb_voices());
        mixer_.render(out, step);
        out += step * 2;
        frames -= step;
    }
}

void AudioOutput::feed(void* userdata, SDL_AudioStream* stream, int wanted_bytes, int)
{
    auto* self = static_cast<AudioOutput*>(userdata);
    int16_t buffer[kBlock * 2];
    int frames_left = wanted_bytes / 4;
    while (frames_left > 0) {
        const int frames = frames_left < kBlock ? frames_left : kBlock;
        if (self->held_) {
            std::fill(buffer, buffer + frames * 2, int16_t(0));
        } else {
            self->mix(buffer, frames);
        }
        SDL_PutAudioStreamData(stream, buffer, frames * 4);
        frames_left -= frames;
    }
}

void AudioOutput::play_silently(int frames)
{
    int16_t buffer[kBlock * 2];
    while (frames > 0) {
        const int step = frames < kBlock ? frames : kBlock;
        mix(buffer, step);
        frames -= step;
    }
}

}  // namespace audio
