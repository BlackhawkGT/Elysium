#include "audio/music.h"

#include "platform/ps1_numbers.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>

namespace music {
namespace {

constexpr int kControllerDataEntry = 6;
constexpr int kControllerVolume = 7;
constexpr int kControllerPan = 10;
constexpr int kControllerExpression = 11;
constexpr int kControllerNrpn = 99;
constexpr int kLoopStart = 20;
constexpr int kLoopEnd = 30;
constexpr int kLoopForever = 127;
constexpr uint8_t kMetaTempo = 0x51;
constexpr uint8_t kMetaEnd = 0x2F;
// The events start after the tune's 4 numbers
constexpr size_t kFirstEvent = 12;

// Each step of the music timer takes 2.4 ms off the wait for the next events (US program file 0x8002139C).
constexpr int32_t kStepNanoseconds = 2400000;

// Nanoseconds per tick, as the PS1 works them out (0x80020F24, 0x80021FD8)
uint32_t nanoseconds_per_tick(uint32_t microseconds_per_beat, uint32_t ticks_per_beat)
{
    return microseconds_per_beat * 1000u / ticks_per_beat;
}

// A score that never goes back to where it was before is cut after this many jumps back, which no tune of the game
// reaches
constexpr size_t kMostJumps = 256;

// Reads a tune's events as the PS1's music code does (0x80021D38 to 0x80021ED8)
struct Reader {
    using Change = Score::Change;
    struct Channel {
        uint8_t instrument = 0;
        uint8_t volume = 127;
        uint8_t pan = 64;
        int bend = 0;  // -8192 to 8191
        bool operator==(const Channel&) const = default;
    };
    // Everything that decides what is read next
    struct Place {
        std::array<Channel, 16> channels{};
        size_t position = kFirstEvent;
        uint8_t status = 0;
        uint32_t nanoseconds_per_tick = 0;
        int32_t wait = 0;               // nanoseconds until the next events
        uint32_t next_wait_ticks = 1;   // the wait after them, read after the last events
        int last_nrpn = -1;
        bool loop_start_pending = false;  // set the loop start once the event that marks it is done
        bool loop_end_seen = false;       // the event just run marked the loop's end
        bool loop_end_marked = false;     // marked with no wait after it, so it jumps back at the tune's end
        bool has_loop = false;
        size_t loop_position = 0;
        uint8_t loop_status = 0;  // the status the events at the loop's start go on with, when they leave it out
        int loop_repeats = 0;     // -1 repeats forever
        bool operator==(const Place&) const = default;
    };

    std::span<const uint8_t> tune;
    bool repeat = false;
    uint32_t ticks_per_beat = 48;
    Place at;
    bool playing = true;
    bool reached_end = false;
    uint16_t loops = 0;    // jumps back to a loop's start since this was last cleared
    bool jumped = false;   // went back, to a loop's start or to the tune's
    std::vector<Change>* read = nullptr;  // where the events' changes go

    uint8_t next_byte() { return at.position < tune.size() ? tune[at.position++] : 0; }

    void jump_to_loop()
    {
        at.position = at.loop_position;
        at.status = at.loop_status;
        if (at.loop_repeats > 0) {
            --at.loop_repeats;
        }
        ++loops;
        jumped = true;
    }

    void controller(int channel, int number, int value)
    {
        Channel& c = at.channels[size_t(channel)];
        switch (number) {
        // Only the notes started after them take these (0x80021BFC, 0x80021C14)
        case kControllerVolume:
            c.volume = uint8_t(value);
            break;
        case kControllerPan:
            c.pan = uint8_t(value);
            break;
        case kControllerExpression:
            read->push_back({Change::Kind::kExpression, uint8_t(channel), 0, 0, uint8_t(value), 0, 0, 0});
            break;
        case kControllerNrpn:
            at.last_nrpn = value;
            at.loop_end_seen = value == kLoopEnd;
            break;
        case kControllerDataEntry:
            if (at.last_nrpn == kLoopStart) {
                at.loop_repeats = value == kLoopForever ? -1 : value;
                at.loop_start_pending = true;
            }
            break;
        default:
            break;
        }
    }

    // Runs the next event and returns the ticks until the one after it
    uint32_t run_event()
    {
        if (at.position >= tune.size()) {
            playing = false;
            return 0;
        }
        if (tune[at.position] >= 0x80) {
            at.status = tune[at.position++];
        } else if (at.status == 0) {
            playing = false;  // a value without an event, which no tune of the game has
            return 0;
        }
        const int kind = at.status >> 4, channel = at.status & 15;
        if (at.status == 0xFF) {
            const uint8_t meta = next_byte();
            if (meta == kMetaTempo) {
                const uint32_t a = next_byte(), b = next_byte(), c = next_byte();
                at.nanoseconds_per_tick = nanoseconds_per_tick(a << 16 | b << 8 | c, ticks_per_beat);
            } else if (meta == kMetaEnd && at.loop_end_marked && at.has_loop && at.loop_repeats != 0) {
                at.loop_end_marked = false;
                jump_to_loop();
                return 0;
            } else if (meta == kMetaEnd && repeat) {
                at.position = kFirstEvent;
                at.status = 0;
                jumped = true;
                return 0;
            } else if (meta == kMetaEnd) {
                reached_end = true;
                playing = false;
                return 0;
            } else {
                playing = false;
                return 0;
            }
            at.status = 0;
        } else if (kind == 0x9 || kind == 0x8) {
            const uint8_t note = next_byte(), velocity = next_byte();
            read->push_back({Change::Kind::kNote, uint8_t(channel), at.channels[size_t(channel)].instrument, note,
                             kind == 0x9 ? velocity : uint8_t(0), 0, 0, 0});
        } else if (kind == 0xB) {
            const int number = next_byte(), value = next_byte();
            controller(channel, number, value);
        } else if (kind == 0xC) {
            at.channels[size_t(channel)].instrument = next_byte();
        } else if (kind == 0xE) {
            const int low = next_byte(), high = next_byte();
            at.channels[size_t(channel)].bend = (high << 7 | low) - 0x2000;
            read->push_back({Change::Kind::kBend, uint8_t(channel), 0, 0, 0, 0, 0, 0});
        } else {
            next_byte();
            if (kind == 0xA) {
                next_byte();
            }
        }
        // The ticks until the next event
        uint32_t delta = 0;
        uint8_t byte;
        do {
            byte = next_byte();
            delta = delta << 7 | (byte & 0x7F);
        } while (byte & 0x80);
        if (at.loop_start_pending) {
            at.loop_position = at.position;
            at.loop_status = at.status;
            at.has_loop = true;
            at.loop_start_pending = false;
        }
        // A loop end with a wait after it jumps back at once. Without one, the events at its tick still run and the
        // jump comes at the tune's end (0x80021D38, 0x80021ED8)
        if (at.loop_end_seen) {
            at.loop_end_seen = false;
            if (delta == 0) {
                at.loop_end_marked = true;
            } else if (at.has_loop && at.loop_repeats != 0) {
                jump_to_loop();
            }
        }
        return delta;
    }
};

}  // namespace

std::vector<std::span<const uint8_t>> tunes(std::span<const uint8_t> contents)
{
    std::vector<std::span<const uint8_t>> found;
    size_t at = 0;
    while (at + 12 <= contents.size()) {
        const uint32_t size = read_u32(contents.data() + at);
        if (size < 12 || at + size > contents.size()) {
            break;
        }
        found.push_back(contents.subspan(at, size));
        at += size;
    }
    return found;
}

bool Score::read(std::span<const uint8_t> tune, bool repeat, std::string& error)
{
    *this = {};
    if (tune.size() < kFirstEvent || read_u32(tune.data()) != tune.size() || read_u16(tune.data() + 8) == 0) {
        error = "not a tune";
        return false;
    }
    Reader r;
    r.tune = tune;
    r.repeat = repeat;
    r.ticks_per_beat = read_u16(tune.data() + 8);
    r.at.nanoseconds_per_tick =
        std::max(nanoseconds_per_tick(read_u32(tune.data() + 4), r.ticks_per_beat), uint32_t(kStepNanoseconds));
    std::vector<Change> next;  // read, to happen at the next moment
    r.read = &next;
    // Where the reader stood after each moment that went back, to find where the tune repeats itself
    struct Seen {
        Reader::Place at;
        std::vector<Change> next;
        size_t moment;
    };
    std::vector<Seen> seen;
    for (uint32_t step = 1;; ++step) {
        r.at.wait = int32_t(uint32_t(r.at.wait) - uint32_t(kStepNanoseconds));
        if (r.at.wait > 0) {
            continue;
        }
        Moment moment{step, uint32_t(changes.size()), uint32_t(next.size()), 0, false, false};
        changes.insert(changes.end(), next.begin(), next.end());
        next.clear();
        const uint32_t ticks = r.at.next_wait_ticks;
        uint32_t delta = 0;
        r.loops = 0;
        r.jumped = false;
        for (int events = 0; r.playing && delta == 0; ++events) {
            if (events == 100000) {
                r.playing = false;  // a loop without any wait in it, which no tune of the game has
                break;
            }
            delta = r.run_event();
        }
        moment.loops = r.loops;
        if (!r.playing) {
            moment.ends = true;
            moment.reached_end = r.reached_end;
            moments.push_back(moment);
            return true;
        }
        r.at.next_wait_ticks = delta;
        r.at.wait = int32_t(ticks * r.at.nanoseconds_per_tick);
        // The changes take the channels as they stand once the step's events are read
        for (Change& change : next) {
            const Reader::Channel& c = r.at.channels[change.channel];
            change.volume = c.volume;
            change.pan = c.pan;
            change.bend = int16_t(c.bend);
        }
        moments.push_back(moment);
        if (!r.jumped) {
            continue;
        }
        for (const Seen& s : seen) {
            if (s.at == r.at && s.next == next) {
                again = int(s.moment) + 1;
                again_steps = step - moments[s.moment].step;
                return true;
            }
        }
        if (seen.size() == kMostJumps) {
            SDL_Log("A tune never comes back to where it was, and is cut after %zu loops", kMostJumps);
            moments.back().ends = true;
            return true;
        }
        seen.push_back({r.at, next, moments.size() - 1});
    }
}

void Tune::find_samples(audio::SampleStore& store, uint32_t place)
{
    samples.assign(bank->instruments.size(), {});
    for (size_t i = 0; i < bank->instruments.size(); ++i) {
        for (const sound_bank::Tone& tone : bank->instruments[i].tones) {
            samples[i].push_back(store.at(place + tone.sample));
        }
    }
}

bool Tune::read(std::span<const uint8_t> tune, bool repeat, const sound_bank::Bank& tune_bank,
                audio::SampleStore& store, uint32_t place, std::string& error)
{
    auto read_score = std::make_shared<Score>();
    if (!read_score->read(tune, repeat, error)) {
        return false;
    }
    score = std::move(read_score);
    bank = std::make_shared<sound_bank::Bank>(tune_bank);
    find_samples(store, place);
    return true;
}

void Player::start(const Tune& tune, audio::Mixer& mixer, NotePitch note_pitch, int voice_count)
{
    stop();
    tune_ = &tune;
    mixer_ = &mixer;
    note_pitch_ = note_pitch;
    if (pool_->count_ != voice_count) {
        pool_->resize(voice_count);
    }
    next_ = 0;
    steps_ = passed_ = 0;
    loops_played_ = 0;
    reached_end_ = false;
    playing_ = true;
    pool_->playing_[size_t(number_)] = true;
    pool_->level_[size_t(number_)] = (setting_ * level_) >> 14;
}

void Player::stop()
{
    release_voices();
    playing_ = false;
    pool_->playing_[size_t(number_)] = false;
}

// Its notes end and its voices are free for the other tunes
void Player::release_voices()
{
    uint64_t ours = 0;
    for (size_t i = 0; i < size_t(pool_->count_); ++i) {
        Voice& voice = pool_->voices_[i];
        if (owns(voice)) {
            ours |= uint64_t(1) << i;
            voice.held = false;
            voice.tune = -1;
        }
    }
    if (mixer_ && ours) {
        mixer_->key_off(ours);
    }
}

// One step of the PS1's timer (0x8002139C). When the wait is over, the last events' notes start and the next events
// are read, so every note starts one tick after its place in the tune.
void Player::step()
{
    if (!playing_) {
        return;
    }
    ++steps_;
    const Score& score = *tune_->score;
    if (next_ >= score.moments.size() || score.moments[next_].step + passed_ != steps_) {
        return;
    }
    play(score.moments[next_]);
    if (playing_ && ++next_ == score.moments.size() && score.again >= 0) {
        next_ = size_t(score.again);
        passed_ += score.again_steps;
    }
}

uint32_t Player::idle_steps() const
{
    const Score& score = *tune_->score;
    if (!playing_ || next_ >= score.moments.size()) {
        return UINT32_MAX;
    }
    return score.moments[next_].step + passed_ - steps_ - 1;
}

void Player::set_master_volume(int setting, int level)
{
    setting_ = std::clamp(setting, 0, 127);
    level_ = std::clamp(level, 0, 0x3FFF);
    pool_->level_[size_t(number_)] = (setting_ * level_) >> 14;
    for (size_t i = 0; i < size_t(pool_->count_); ++i) {
        if (owns(pool_->voices_[i]) && pool_->voices_[i].tone) {
            set_volume(int(i));
        }
    }
}

void Player::set_layer(uint16_t channels, int level)
{
    level = std::clamp(level, 0, 0x3FFF);
    if (channels == layer_channels_ && level == layer_level_) {
        return;
    }
    layer_channels_ = channels;
    layer_level_ = level;
    for (size_t i = 0; i < size_t(pool_->count_); ++i) {
        if (owns(pool_->voices_[i]) && pool_->voices_[i].tone) {
            set_volume(int(i));
        }
    }
}

void Player::set_mono(bool mono)
{
    if (mono == mono_) {
        return;
    }
    mono_ = mono;
    for (size_t i = 0; i < size_t(pool_->count_); ++i) {
        if (owns(pool_->voices_[i]) && pool_->voices_[i].tone) {
            set_volume(int(i));
        }
    }
}

uint64_t Player::reverb_voices() const
{
    uint64_t voices = 0;
    for (size_t i = 0; i < size_t(pool_->count_); ++i) {
        const Voice& voice = pool_->voices_[i];
        if (owns(voice) && voice.tone && voice.tone->reverb) {
            voices |= uint64_t(1) << i;
        }
    }
    return voices;
}

// Starts the last events' notes and stops the ones that ended, as the PS1 does once their wait is over (0x800224EC),
// then counts the moment's loops and may end the tune
void Player::play(const Score::Moment& moment)
{
    bool quieter = false;
    // While another tune plays louder, this one starts no notes and lets its voices go
    for (int other = 0; other < VoicePool::kTunes; ++other) {
        if (other != number_ && pool_->playing_[size_t(other)] &&
            pool_->level_[size_t(other)] > pool_->level_[size_t(number_)]) {
            release_voices();
            quieter = true;
            break;
        }
    }
    if (!quieter && moment.changes > 0) {
        silent_count_ = 0;
        for (int v = pool_->count_ - 1; v >= 0; --v) {
            if (!pool_->voices_[size_t(v)].held && mixer_->envelope_level(v) == 0) {
                silent_[size_t(silent_count_++)] = v;
            }
        }
        uint64_t taken = 0;
        keys_ = 0;
        for (uint32_t k = 0; k < moment.changes; ++k) {
            const Change& change = tune_->score->changes[moment.first_change + k];
            if (change.kind == Change::Kind::kNote) {
                note(change, taken);
                continue;
            }
            // A bend or an expression change reaches every held note of its channel, whatever its tune (0x80022BA4,
            // 0x80022D50). Notes started later don't take it.
            for (size_t v = 0; v < size_t(pool_->count_); ++v) {
                Voice& voice = pool_->voices_[v];
                if (!voice.held || voice.channel != change.channel) {
                    continue;
                }
                if (change.kind == Change::Kind::kBend) {
                    set_pitch(int(v), change.bend);
                } else {
                    voice.volume = int16_t(voice.start_volume * change.value / 127);
                    set_volume(int(v));
                }
            }
        }
        mixer_->key_on(keys_);
    }
    loops_played_ += moment.loops;
    if (moment.ends) {
        reached_end_ = moment.reached_end;
        stop();
    }
}

// A note starts or ends on each tone that covers it, of the channel's instrument as the event ran (0x800220DC). A
// start whose volume comes out 0 ends the note instead (0x80022790).
void Player::note(const Change& change, uint64_t& taken)
{
    const sound_bank::Bank& bank = *tune_->bank;
    if (change.instrument >= bank.instruments.size()) {
        return;
    }
    const sound_bank::Instrument& instrument = bank.instruments[change.instrument];
    // The bank's and the instrument's volumes together, as the program change keeps them (0x80021D9C)
    const int bank_and_instrument = bank.volume * instrument.volume / 127;
    for (const sound_bank::Tone& tone : instrument.tones) {
        if (change.note < tone.lowest_note || change.note > tone.highest_note) {
            continue;
        }
        // As the PS1 works it out when the note starts, in whole numbers (0x8002223C)
        const int volume = bank_and_instrument * tone.volume * change.volume * change.value / (127 * 127 * 127);
        if (volume > 0) {
            start_tone(change, instrument, tone, volume, taken);
        } else {
            end_tone(tone, change.note);
        }
    }
}

// The tone plays on a silent voice, else on the first one that is another tune's, holds a lower priority tone, or is
// one of the same priority already taken over at this step. Without one, it isn't played.
void Player::start_tone(const Change& change, const sound_bank::Instrument& instrument, const sound_bank::Tone& tone,
                        int volume, uint64_t& taken)
{
    int v = -1;
    if (silent_count_ > 0) {
        v = silent_[size_t(--silent_count_)];
    } else {
        for (size_t i = 0; i < size_t(pool_->count_) && v < 0; ++i) {
            const Voice& other = pool_->voices_[i];
            if (!owns(other) || other.priority < tone.priority ||
                (other.priority == tone.priority && (taken >> i & 1))) {
                v = int(i);
            }
        }
        if (v < 0) {
            return;
        }
        taken |= uint64_t(1) << v;
    }
    const int pan = instrument.pan != 64 ? instrument.pan : change.pan != 64 ? change.pan : tone.pan;
    pool_->voices_[size_t(v)] = {number_, true, change.channel, change.note, change.value, tone.priority, &tone,
                                 &instrument, int16_t(volume), int16_t(volume), uint8_t(pan)};
    const size_t instrument_number = size_t(&instrument - tune_->bank->instruments.data());
    mixer_->set_sample(v, tune_->samples[instrument_number][size_t(&tone - instrument.tones.data())].get(), true);
    mixer_->set_envelope(v, audio::Envelope::from_chip(tone.envelope1, tone.envelope2));
    set_pitch(v, change.bend);
    set_volume(v);
    keys_ |= uint64_t(1) << v;
}

// The note ends on the first voice that holds this tone and note for the tune, whatever its channel (0x800221AC). If
// that note was to start in this step, it never does.
void Player::end_tone(const sound_bank::Tone& tone, int note)
{
    for (size_t v = 0; v < size_t(pool_->count_); ++v) {
        Voice& voice = pool_->voices_[v];
        if (owns(voice) && voice.held && voice.tone == &tone && voice.note == note) {
            voice.held = false;
            const uint64_t key = uint64_t(1) << v;
            keys_ &= ~key;
            mixer_->key_off(key);
            return;
        }
    }
}

// As the PS1's music does it (0x8002223C, 0x80022BA4), the fine tuning and the bend place the note between two
// semitones in 128ths, and its pitch lies on a straight line between theirs
void Player::set_pitch(int v, int bend)
{
    const Voice& voice = pool_->voices_[size_t(v)];
    const sound_bank::Tone& tone = *voice.tone;
    int note = voice.note << 7 | tone.fine_tune;
    if (bend < 0) {
        note += -(-bend * (tone.bend_down << 7)) / 8191;
    } else if (bend > 0) {
        note += bend * (tone.bend_up << 7) / 8191;
    }
    const int semitones = int(uint32_t(note & 0x3F80) >> 7) - tone.center_note;
    const uint32_t low = uint32_t(note_pitch_(semitones));
    const uint32_t high = uint32_t(note_pitch_(semitones + 1));
    mixer_->set_pitch(v, uint16_t(low + ((uint32_t(note & 0x7F) * (high - low)) >> 7)));
}

// A voice's volume in whole numbers, as the PS1's music code works it out (0x8001F3D4, 0x800229A4 to 0x80022A88)
void Player::set_volume(int v)
{
    const Voice& voice = pool_->voices_[size_t(v)];
    const int full = voice.volume * (voice.volume * 16383) / 16129;
    int left = full, right = full;
    if (!mono_ && voice.pan < 64) {
        right = (full * voice.pan) >> 6;
    } else if (!mono_ && voice.pan > 64) {
        left = (full * (127 - voice.pan)) >> 6;
    }
    if (level_ < 0x3FFF) {
        left = (left * level_) >> 14;
        right = (right * level_) >> 14;
    }
    if (layer_channels_ >> voice.channel & 1) {
        left = (left * layer_level_) >> 14;
        right = (right * layer_level_) >> 14;
    }
    mixer_->set_volume(v, uint16_t(left * setting_ / 127), uint16_t(right * setting_ / 127));
}

Music::Music(audio::Mixer& mixer, NotePitch note_pitch)
    : mixer_(mixer), note_pitch_(note_pitch), players_{{{pool_, 0}, {pool_, 1}, {pool_, 2}, {pool_, 3}}}
{
}

void Music::start(int channel, const Tune& tune, int voices)
{
    players_[size_t(channel)].start(tune, mixer_, note_pitch_, voices);
}

void Music::stop(int channel)
{
    players_[size_t(channel)].stop();
}

void Music::set_volume(int channel, int setting, int level)
{
    players_[size_t(channel)].set_master_volume(setting, level);
}

void Music::set_layer(int channel, uint16_t tracks, int level)
{
    players_[size_t(channel)].set_layer(tracks, level);
}

void Music::set_mono(bool mono)
{
    for (Player& player : players_) {
        player.set_mono(mono);
    }
}

// The PS1 runs its music timer's step before the mix goes on past it (0x8001D708). A step whose tunes have nothing to
// do is only counted, so the mix runs on through it.
int Music::advance(int frames)
{
    if (sixths_ >= kSixthsPerStep) {
        sixths_ -= kSixthsPerStep;
        for (Player& player : players_) {
            if (player.playing()) {
                player.step();
            }
        }
    }
    uint32_t idle = uint32_t(frames) * 6 / kSixthsPerStep + 1;
    for (const Player& player : players_) {
        if (player.playing()) {
            idle = std::min(idle, player.idle_steps());
        }
    }
    // Up to the step after the idle ones, which then runs before the next frames
    const int64_t until = (int64_t(kSixthsPerStep) * (idle + 1) - sixths_ + 5) / 6;
    frames = int(std::min<int64_t>(frames, until));
    // The steps whose frames start within these
    const uint32_t passed = uint32_t((sixths_ + frames * 6 - 6) / kSixthsPerStep);
    for (Player& player : players_) {
        if (player.playing()) {
            player.pass(passed);
        }
    }
    sixths_ += frames * 6 - passed * kSixthsPerStep;
    return frames;
}

uint64_t Music::reverb_voices() const
{
    uint64_t voices = 0;
    for (const Player& player : players_) {
        voices |= player.reverb_voices();
    }
    return voices;
}

}  // namespace music
