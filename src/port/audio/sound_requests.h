#pragma once
// Requests from the game's thread to the mixing thread, sent a frame's worth at a time, so neither waits for the
// other. The mixing thread takes them before each block it mixes, and never waits, asks for memory or frees any.
#include "audio/mixer.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

namespace music {
class Music;
struct Tune;
}  // namespace music

namespace audio {

struct SoundRequest {
    enum class Kind : uint8_t {
        kVolume,
        kPitch,
        kSample,
        kEnvelope,
        kKeyOn,
        kKeyOff,
        kSilence,
        kMuffling,
        kReverbVoices,
        kLimitedVoices,
        kDetailed,
        kSongRun,
        kGameSongRun,
        kHoldSongs,
        kPutSong,
        kMainVolume,
        kReverbVolume,
        kReverbEnabled,
        kClearReverb,
        kClipVolume,
        kClipMix,
        kPlayClip,
        kStopClip,
        kStartTune,
        kChangeTune,
        kStopTune,
        kTuneVolume,
        kTuneLayer,
        kMono,
    };
    struct Volume {
        int32_t left, right;
    };
    struct SongPlace {
        uint64_t run;
        uint32_t position;  // in 4096ths of a sample
    };
    struct ClipMix {
        uint8_t volume;
        bool mono;
    };
    struct TuneStart {
        const music::Tune* tune;
        int voices;
    };
    struct TuneVolume {
        int setting, level;
    };
    struct TuneLayer {
        uint16_t tracks;
        int level;
    };

    Kind kind{};
    uint8_t voice = 0;  // the voice, or the music channel
    union {
        uint64_t voices = 0;  // a bit for each
        uint64_t run;         // of the staff roll's song, as the mixer counts them
        SongPlace place;
        Volume volume;
        uint16_t pitch;
        const Sample* sample;
        Envelope::Settings envelope;
        float highest_pitch;
        bool on;
        SongRun* song_run;
        ClipSamples* clip;
        ClipMix clip_mix;
        TuneStart start;
        const music::Tune* tune;
        TuneVolume tune_volume;
        TuneLayer layer;
    };
};

class SoundRequests {
public:
    // ---- On the game's thread, named as the mixer's and the music's calls ----
    void set_volume(int voice, uint16_t left, uint16_t right);
    void set_pitch(int voice, uint16_t pitch);
    void set_sample(int voice, const Sample* sample);
    void set_envelope(int voice, const Envelope::Settings& settings);
    void key_on(uint64_t voices);
    void key_off(uint64_t voices);
    void silence(uint64_t voices);
    void set_muffling(int voice, float highest_pitch);
    void set_reverb_voices(uint64_t voices);
    void set_limited_voices(uint64_t voices);
    void set_detailed(bool detailed);
    void add_song_run(int voice, SongRun* run);
    void set_song_run(int voice, uint64_t run);
    void hold_songs(bool held);
    void put_song(int voice, uint64_t run, uint32_t position);
    void set_main_volume(uint16_t left, uint16_t right);
    void set_reverb_volume(int16_t left, int16_t right);
    void set_reverb_enabled(bool enabled);
    void clear_reverb();
    void set_clip_volume(int16_t left, int16_t right);
    void set_clip_mix(uint8_t volume, bool mono);
    void play_clip(ClipSamples* clip);
    void stop_clip();
    void start_tune(int channel, const music::Tune* tune, int voices);
    void change_tune(int channel, const music::Tune* tune);
    void stop_tune(int channel);
    void set_tune_volume(int channel, int setting, int level);
    void set_tune_layer(int channel, uint16_t tracks, int level);
    void set_mono(bool mono);

    // Also lets go of what was kept and is no longer used
    void send();
    // Keeps `thing` until the mixing thread has taken every request written so far
    void keep(std::shared_ptr<const void> thing);
    // A mark for the requests written so far, and whether the mixing thread has taken all of them
    uint64_t mark() const;
    bool taken(uint64_t mark) const;

    // ---- On the thread that mixes ----
    void take(Mixer& mixer, music::Music& music);

private:
    SoundRequest& write(SoundRequest::Kind kind, int voice = 0);

    // How many sends the mixing thread may be behind, half a second of the game's frames at 30 FPS, though it takes
    // them before each block it mixes. Requests written after that go out with a later send.
    static constexpr int kSends = 16;
    std::vector<SoundRequest> writing_;
    std::array<std::vector<SoundRequest>, kSends> sent_requests_;
    std::atomic<uint64_t> sent_{0};
    std::atomic<uint64_t> taken_{0};
    struct Kept {
        std::shared_ptr<const void> thing;
        uint64_t mark;
    };
    std::vector<Kept> kept_;
};

}  // namespace audio
