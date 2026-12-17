#pragma once
// The game's music, tunes of MIDI-style events (chunk types 8, 9, 15 and 16, each followed by its sound bank), played
// on the mixer. Loop markers are controller 99 set to 20 (start) or 30 (end), and controller 6 is the repeat count.
#include "audio/samples.h"
#include "audio/sound_bank.h"
#include "audio/mixer.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace music {

// The tunes in a music chunk's contents, one after the other
std::vector<std::span<const uint8_t>> tunes(std::span<const uint8_t> contents);

// The PS1 runs its music from a timer at 33868800 / 8 / 10000 = 423.36 steps a second (0x8001D708), a step every
// 104 1/6 sample frames, counted here in sixths of a frame.
constexpr int kSixthsPerStep = 625;

// A tune read once through as the PS1's music timer runs it (0x8002139C), with what happens at each step and where it
// goes on after the last
struct Score {
    // A note with a velocity of 0 ends. The volume, pan and bend are the channel's once its step's events were read.
    struct Change {
        enum class Kind : uint8_t { kNote, kBend, kExpression };
        Kind kind;
        uint8_t channel;
        uint8_t instrument;  // the channel's as the event ran
        uint8_t note;
        uint8_t value;  // the velocity or the expression
        uint8_t volume;
        uint8_t pan;
        int16_t bend;  // -8192 to 8191
        bool operator==(const Change&) const = default;
    };
    // At its step the last events' changes happen and the next events are read, which may loop back or end the tune
    struct Moment {
        uint32_t step;
        uint32_t first_change;
        uint32_t changes;
        uint16_t loops;    // jumps back to the loop's start while the next events were read
        bool ends;         // the tune stops here, and its notes are let go
        bool reached_end;  // at its end event, not at an error
    };
    std::vector<Change> changes;
    std::vector<Moment> moments;
    // After the last moment the tune goes on at moment `again`, `again_steps` steps on, or ends there (-1)
    int again = -1;
    uint32_t again_steps = 0;

    // With repeat, the tune starts over at its end, as the PS1 does in mode 1 (0x80021ED8)
    bool read(std::span<const uint8_t> tune, bool repeat, std::string& error);
    // 0 when it goes on forever
    uint32_t end_step() const { return again < 0 && !moments.empty() ? moments.back().step : 0; }
};

// A tune ready to play, with each tone's sample by instrument and tone
struct Tune {
    std::shared_ptr<const Score> score;
    std::shared_ptr<const sound_bank::Bank> bank;
    std::vector<std::vector<std::shared_ptr<const audio::Sample>>> samples;
    // The bank's samples start at `place` in the store
    void find_samples(audio::SampleStore& store, uint32_t place);
    // For the tools and the tests
    bool read(std::span<const uint8_t> tune, bool repeat, const sound_bank::Bank& bank, audio::SampleStore& store,
              uint32_t place, std::string& error);
};

// A note's pitch for the mixer, 0x1000 for its sample's own rate, from how many semitones it lies above or below the
// tone's center note, as the game's CalculateSoundNotePitch (US 0x8001F2A8) gives it
using NotePitch = int32_t (*)(int32_t semitones);

class Player;

// The music's voices, shared by the tunes that play together, as the PS1's 16 are (0x800224EC). A tune quieter than
// another one that plays starts no notes.
class VoicePool {
public:
    static constexpr int kTunes = 4;
    void resize(int voice_count)
    {
        count_ = std::min(voice_count, audio::kVoiceCount);
        voices_.fill({});
    }

private:
    friend class Player;
    struct Voice {
        int tune = -1;      // the tune whose note it plays, or -1
        bool held = false;  // the note hasn't ended yet
        uint8_t channel = 0;
        uint8_t note = 0;
        uint8_t velocity = 0;
        uint8_t priority = 0;  // its tone's
        const sound_bank::Tone* tone = nullptr;
        const sound_bank::Instrument* instrument = nullptr;
        int16_t start_volume = 0;  // 0 to 127, as the note started
        int16_t volume = 0;        // as an expression change has scaled it since
        uint8_t pan = 64;          // as the note started
    };
    std::array<Voice, audio::kVoiceCount> voices_{};
    int count_ = 0;
    std::array<int, kTunes> level_{};  // the music volume setting times the tune's level, 0 to 127
    std::array<bool, kTunes> playing_{};
};

class Player {
public:
    // Plays as tune `number` (0 to 3) of `pool`, on its voices
    Player(VoicePool& pool, int number) : pool_(&pool), number_(number) {}
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    // The tune must stay while it plays
    void start(const Tune& tune, audio::Mixer& mixer, NotePitch note_pitch, int voice_count);
    // Goes on with the same score and bank, whose samples now lie elsewhere
    void change(const Tune& tune) { tune_ = &tune; }
    void stop();
    // One step of the PS1's music timer
    void step();
    // The steps before the next one that has something to do
    uint32_t idle_steps() const;
    // Skips steps that have nothing to do
    void pass(uint32_t steps) { steps_ += steps; }
    bool playing() const { return playing_; }
    int loops_played() const { return loops_played_; }
    bool reached_end() const { return reached_end_; }  // stopped at the tune's end event, not at an error
    // The voices playing tones that take part in the area's reverb
    uint64_t reverb_voices() const;
    // The game's music volume (0 to 127) and the level of the tune's music channel (0 to 0x3FFF, lower while it fades)
    void set_master_volume(int setting, int level);
    int level() const { return level_; }
    // The MIDI channels in `channels` (bit n for channel n) play at `level` (0 to 0x3FFF) of their volume, like
    // Elysium's beat (0x80022FD8).
    void set_layer(uint16_t channels, int level);
    // With the mono sound setting no voice is panned
    void set_mono(bool mono);

private:
    using Voice = VoicePool::Voice;
    using Change = Score::Change;

    void play(const Score::Moment& moment);
    void note(const Change& change, uint64_t& taken);
    void start_tone(const Change& change, const sound_bank::Instrument& instrument, const sound_bank::Tone& tone,
                    int volume, uint64_t& taken);
    void end_tone(const sound_bank::Tone& tone, int note);
    void release_voices();
    bool owns(const Voice& voice) const { return voice.tune == number_; }
    void set_pitch(int voice, int bend);
    void set_volume(int voice);

    const Tune* tune_ = nullptr;
    audio::Mixer* mixer_ = nullptr;
    NotePitch note_pitch_ = nullptr;
    VoicePool* pool_;
    int number_;  // which of the pool's tunes this is
    bool playing_ = false;
    int setting_ = 127;
    int level_ = 0x3FFF;
    uint16_t layer_channels_ = 0;
    int layer_level_ = 0x3FFF;
    bool mono_ = false;
    size_t next_ = 0;
    uint32_t steps_ = 0;      // since the start
    uint32_t passed_ = 0;     // the steps of the passes gone back over, which the moments' steps leave out
    std::array<int, audio::kVoiceCount> silent_{};  // the voices that were silent before this step, the lowest last
    int silent_count_ = 0;
    uint64_t keys_ = 0;       // the voices whose notes start once this step's changes are done
    int loops_played_ = 0;
    bool reached_end_ = false;
};

// The game's 4 music channels on the mixing thread, sharing the music's voices and stepped together by the PS1's
// music timer
class Music {
public:
    Music(audio::Mixer& mixer, NotePitch note_pitch);
    // On the mixer's first `voices` voices
    void start(int channel, const Tune& tune, int voices);
    void change(int channel, const Tune& tune) { players_[size_t(channel)].change(tune); }
    void stop(int channel);
    // The game's music volume (0 to 127) and the level of the channel (0 to 0x3FFF)
    void set_volume(int channel, int setting, int level);
    void set_layer(int channel, uint16_t tracks, int level);
    void set_mono(bool mono);
    // Runs the step of the music timer that is due, and returns how many of `frames` sample frames to mix before the
    // next step that has something to do
    int advance(int frames);
    // The voices playing tones that take part in the area's reverb
    uint64_t reverb_voices() const;
    const Player& player(int channel) const { return players_[size_t(channel)]; }

private:
    audio::Mixer& mixer_;
    NotePitch note_pitch_;
    VoicePool pool_;
    std::array<Player, VoicePool::kTunes> players_;
    int sixths_ = 0;  // sixths of a sample frame since the last step
};

}  // namespace music
