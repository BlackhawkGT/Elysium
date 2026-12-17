#pragma once
// Follows the sound chip notes at https://problemkaputt.de/psxspx-sound-processing-unit-spu.htm
#include "audio/reverb.h"
#include "audio/samples.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <vector>

namespace audio {

constexpr int kVoiceCount = 64;
constexpr int kSampleRate = 44100;
// Pairs the mix is played late (2 ms), so the limiter can turn it down smoothly ahead of a peak
constexpr int kLookahead = 88;

// A voice's envelope, stepped once a sample as the sound chip does
struct Envelope {
    enum class Phase : uint8_t { Off, Attack, Decay, Sustain, Release };
    // As the game sets it with SpuSetVoiceADSRAttr. Each rate is a shift, larger for slower, and a step, larger for
    // faster.
    struct Settings {
        uint8_t attack_shift = 0;  // 0 to 31
        uint8_t attack_step = 0;   // 0 to 3
        bool attack_exponential = false;  // a fast rise that slows down near the top
        uint8_t decay_shift = 0;    // 0 to 15
        uint8_t sustain_level = 0;  // 0 to 15, for a level of (n + 1) * 0x800
        uint8_t sustain_shift = 0;
        uint8_t sustain_step = 0;
        bool sustain_exponential = false;
        bool sustain_decreasing = false;
        uint8_t release_shift = 0;
        bool release_exponential = false;
    };
    // From the chip's two 16-bit settings, as the sound banks keep them
    static Settings from_chip(uint16_t first, uint16_t second);

    Settings settings;
    Phase phase = Phase::Off;
    int level = 0;  // 0 to 0x7FFF
    int wait = 0;   // samples until the next step
    void key_on();
    void key_off();
    void stop();
    void step();
    void advance(int64_t samples);
};

// How far a voice has played, kept the same way in the game's time and in the mixer
struct Playback {
    Envelope envelope;
    // 0x1000 plays a sample at 44100 Hz, 0x800 an octave lower, 0x2000 an octave higher
    uint16_t pitch = 0;
    uint64_t position = 0;  // in 4096ths of a sample
    uint64_t length = 0;    // of a sample that ends, in the same units; 0 for one that doesn't
    // From the sample's start. One that ends without repeating stops at its length; with none, as for the staff roll's
    // song, it plays on.
    void key_on(const Sample* sample);
    // The chip plays no faster than 0x4000
    uint32_t step_size() const { return pitch < 0x4000 ? pitch : 0x4000; }
    bool ended() const { return length != 0 && position >= length; }
    // Skips `samples` output samples, and stops if the sample ends within them
    void pass(uint64_t samples);
};

// A run of the staff roll's song as the game hands it over, which the mixer decodes when its turn comes
struct SongRun {
    explicit SongRun(std::vector<uint8_t> bytes);
    std::vector<uint8_t> blocks;
    Sample decoded;
};

// Lets a thread sleep until another wakes it, without a lock, so the mixing thread can do the waking
class ThreadWake {
public:
    void wake();
    // Until wake() is called, or at once if it was since the last wait
    void wait();

private:
    std::atomic<bool> woken_{false};
};

// A voice clip's left/right pairs on their way from the clip player's thread to the mixer, one for each clip so
// nothing read for one plays in the next
class ClipSamples {
public:
    // The mixer wakes `player` when it has played the clip down to less than kAhead
    explicit ClipSamples(ThreadWake* player = nullptr);
    // On the clip player's thread
    void add(const float* left_right, int pairs);
    // All of the clip is added
    void finish();
    // Pairs added and not yet played
    size_t queued() const;
    // What the clip player keeps waiting, a second
    static constexpr size_t kAhead = kSampleRate;
    bool wants_more() const;
    // In seconds
    double played() const;

private:
    friend class Mixer;
    static constexpr size_t kRoom = size_t(1) << 17;  // pairs; the clip player keeps up to about 85000 waiting
    std::vector<float> samples_;
    std::atomic<uint64_t> added_{0};
    std::atomic<uint64_t> taken_{0};  // counting those the mixer went past before they came
    std::atomic<bool> finished_{false};
    ThreadWake* const player_;
};

// The sound chip's voices, mixed in floating point, with more than the PS1's 24 for the sound effects. Only the mixing
// thread uses it; the game's thread sends it requests through SoundRequests.
class Mixer {
public:
    Mixer() = default;
    Mixer(const Mixer&) = delete;
    Mixer& operator=(const Mixer&) = delete;

    // ---- Voices ----
    // 0 to 0x3FFF is silent to full, and 0x4000 to 0x7FFF plays inverted
    void set_volume(int voice, uint16_t left, uint16_t right);
    void set_pitch(int voice, uint16_t pitch);
    // From the voice's next key-on. The sample must stay as it is while the voice may play it.
    void set_sample(int voice, const Sample* sample, bool music = false);
    void set_envelope(int voice, const Envelope::Settings& settings);
    // Voices are given as one bit each, bit 0 for voice 0
    void key_on(uint64_t voices);   // plays the sample set for it, or its song
    void key_off(uint64_t voices);  // to the envelope's release
    void silence(uint64_t voices);  // stops at once, with no release, before their samples are replaced
    // Dulls pitches above about highest_pitch Hz, as distance does; 0 leaves all clear
    void set_muffling(int voice, float highest_pitch);
    // The voices the game sends to the reverb, and those of the music's notes
    void set_reverb_voices(uint64_t voices);
    void set_music_reverb_voices(uint64_t voices);
    // Their mix is held to full scale, so many at once are turned down and one alone never is
    void set_limited_voices(uint64_t voices);
    // Sound detail, which on Detailed blends the music through the windowed sinc
    void set_detailed(bool detailed);
    // 0 to 0x7FFF
    int envelope_level(int voice) const;
    // Asked before the game's thread lets a sample go. Safe from any thread.
    bool plays(const Sample* sample) const;

    // ---- The staff roll's song ----
    // The runs a song voice holds, about 5 seconds of the song. The voice and the game's time need 3 between them; the
    // rest lets the game's thread send runs ahead while the voice falls behind.
    static constexpr int kSongRuns = 8;
    // A voice that comes to the end of its runs waits in silence for the next. A run added after the voice was last
    // keyed off starts a new song for its next key-on.
    void add_song_run(int voice, SongRun* run);
    // Runs played through or dropped, so the game's thread can let them go. Safe from any thread.
    uint64_t song_runs_done(int voice) const;
    // The run the game's time plays. The runs before it go once the voice has played them, and the voice may be put
    // back as far as it.
    void set_song_run(int voice, uint64_t run);
    // While held, the song's voices stay where they are, as the game's time does while it doesn't run
    void hold_songs(bool held);
    // To where the game's time has the song, `position` in 4096ths of a sample
    void put_song(int voice, uint64_t run, uint32_t position);

    // ---- Whole mix ----
    void set_main_volume(uint16_t left, uint16_t right);  // same scale as voice volumes
    // In 32768ths
    void set_reverb_volume(int16_t left, int16_t right);
    void set_reverb_enabled(bool enabled);
    void clear_reverb();

    // ---- The cutscene voices ----
    // As the game sets it for the sound chip, 0x7FFF for full
    void set_clip_volume(int16_t left, int16_t right);
    // The CD drive's volume, in 128ths. With mono each side gets half of both.
    void set_clip_mix(uint8_t volume, bool mono);
    // Once the clip has started, what comes late is skipped, so it keeps its time
    void play_clip(ClipSamples* clip);
    // In fast forward a clip keeps the game's time from its start, even before its first samples come
    void keep_game_time(bool on);
    // Fades out over a moment
    void stop_clip();

    // ---- Output ----
    // `frames` left/right pairs
    void render(int16_t* out, int frames);

private:
    using Phase = Envelope::Phase;

    // A sound that is cut off or started over fades out over 64 samples (about 1.5 ms), and a volume moves to a new
    // setting as fast
    static constexpr int kFadeFrames = 64;
    // So every voice can be cut off at the same moment
    static constexpr int kTailCount = kVoiceCount;
    // The most samples before the current one that the music's windowed sinc reads, its 16 zero crossings at the
    // highest pitch (4 times the sample's rate) and the 2 it lags behind
    static constexpr int kSincBefore = 69;

    // A volume on its way to its setting
    struct Ramp {
        float level = 0;
        float target = 0;
        float step = 0;
        int frames = 0;
        void set(float to, bool at_once)
        {
            target = to;
            frames = at_once ? 0 : kFadeFrames;
            level = at_once ? to : level;
            step = (to - level) / kFadeFrames;
        }
        float next()
        {
            if (frames > 0) {
                level = --frames == 0 ? target : level + step;
            }
            return level;
        }
    };

    struct Voice {
        Ramp volume_left;  // in 32768ths
        Ramp volume_right;
        Playback playback;
        const Sample* next = nullptr;    // for its next key-on
        bool next_music = false;
        const Sample* sample = nullptr;  // null while it plays its song
        bool music = false;              // it plays the music player's sample or a song
        uint64_t run = 0;                // of its song
        int16_t run_before[kSincBefore] = {};  // the end of the run before that one, while it was kept
        float muffled = 0;       // the muffling filter's last sample
        float muffle_share = 1;  // how much of each new sample the filter takes in, 1 when the voice is clear
    };

    // A voice's runs of the staff roll's song, decoded one after the other, numbered from the first it was given
    struct Song {
        std::array<const Sample*, kSongRuns> runs{};
        uint64_t first = 0;  // the oldest run kept
        uint64_t end = 0;    // the number of the next run to come
        AdpcmHistory history;
        int16_t last[3] = {};  // the last 3 samples decoded, which the next run reads before its first
        bool open = false;     // more runs come, since the voice wasn't keyed off after the first
        uint64_t game_run = 0;  // the run the game's time plays
        const Sample* at(uint64_t number) const { return number < end ? runs[number % kSongRuns] : nullptr; }
    };

    // The last moment of a sound that was cut off or started over, faded out and played on top of what follows
    struct Tail {
        int left_to_play = 0;
        int next = 0;
        bool reverb = false;
        bool limited = false;
        float left[kFadeFrames] = {}, right[kFadeFrames] = {};
    };

    // A voice's next output sample after its envelope, in the chip's units; then it moves on. stopped says it played
    // past the end of a sample that ends.
    float play_voice(Voice& v, const Song& song, bool& stopped) const;
    // Takes the mix's next pair and writes the one taken kLookahead pairs before, turned down around peaks
    void play_late(float left, float right, int16_t* out);
    // The music's blend on Detailed
    float sinc_blend(const Voice& v, const Song& song, const Sample& s) const;
    // `k` counts from the start of what the voice plays, and may lie before or past its ends
    int16_t sample_at(const Voice& v, const Song& song, const Sample& s, int64_t k) const;
    // A song voice starts on `run`, with the end of the run before it while that is kept
    static void go_to_run(Voice& v, const Song& song, uint64_t run);
    // Adds the end of a run the song voice leaves to what it keeps of the runs before
    static void keep_run_end(Voice& v, const Sample& run);
    // A free tail plays the next kFadeFrames pairs `next_pair` gives, faded out
    template <typename NextPair>
    void add_tail(bool reverb, bool limited, NextPair next_pair);
    // The voice's next moments, faded out, for a tail to play while the voice itself starts over or stops
    void fade_out(int index);
    void fade_in(int index);
    void drop_song_runs(int index, uint64_t number);
    void next_clip_pair(float& left, float& right);
    size_t clip_waiting() const;

    std::array<Voice, kVoiceCount> voices_{};
    std::array<Song, kVoiceCount> songs_{};
    // Each voice's sample and next sample, for the game's thread
    std::array<std::atomic<const Sample*>, kVoiceCount> playing_{};
    std::array<std::atomic<const Sample*>, kVoiceCount> next_{};
    std::array<std::atomic<uint64_t>, kVoiceCount> runs_done_{};
    std::array<Tail, kTailCount> tails_{};
    uint64_t reverb_voices_ = 0;
    uint64_t music_reverb_voices_ = 0;
    uint64_t limited_voices_ = 0;
    bool detailed_ = false;
    bool songs_held_ = false;
    float limited_gain_ = 1;  // how far the limited mix is turned down now
    std::array<float, 2 * kLookahead> late_{};     // the pairs waiting to be played, left and right
    std::array<float, kLookahead> late_down_{};     // how far each is turned down, 0 to 1
    int late_next_ = 0;
    float peak_down_ = 0;                           // how far the last peak was turned down
    int since_peak_ = kLookahead;                   // pairs taken since it
    int main_left_ = 0x7FFE;
    int main_right_ = 0x7FFE;

    Reverb reverb_;
    bool reverb_enabled_ = false;

    Ramp clip_volume_left_{32767, 32767};
    Ramp clip_volume_right_{32767, 32767};
    Ramp clip_own_{1, 1};    // how much of each side plays on itself
    Ramp clip_other_{0, 0};  // and on the other side
    ClipSamples* clip_ = nullptr;
    bool clip_started_ = false;
    bool game_time_ = false;
    uint64_t clip_missed_ = 0;  // pairs the mixer went past before they came
};

}  // namespace audio
