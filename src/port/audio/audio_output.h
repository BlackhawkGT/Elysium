#pragma once
// Plays the mixer through the default sound device with an SDL3 audio stream; SDL_INIT_AUDIO must come first.
#include <cstdint>
#include <string>

struct SDL_AudioStream;

namespace music {
class Music;
}

namespace audio {

class SoundRequests;
class Mixer;

class AudioOutput {
public:
    AudioOutput(SoundRequests& requests, music::Music& music, Mixer& mixer)
        : requests_(requests), music_(music), mixer_(mixer)
    {
    }
    AudioOutput(const AudioOutput&) = delete;
    AudioOutput& operator=(const AudioOutput&) = delete;
    ~AudioOutput();

    bool open(std::string& error);  // starts playing at once
    void close();
    // While held, the sound device gets silence and the game's thread mixes in the game's time
    void hold(bool held);
    // Takes in the requests sent so far, then mixes 2 samples a frame into `out`
    void mix(int16_t* out, int frames);
    // Makes and drops `frames` sample frames as the sound device would, for fast forward and running without a device
    void play_silently(int frames);

private:
    static void feed(void* userdata, SDL_AudioStream* stream, int wanted_bytes, int total_bytes);

    SoundRequests& requests_;
    music::Music& music_;
    Mixer& mixer_;
    SDL_AudioStream* stream_ = nullptr;
    bool held_ = false;
};

}  // namespace audio
