// The PS1's sound library, answered by the mixer's voices with the library's rules for the values (US SLUS_011.40),
// and no sound memory, registers or transfers in between.
#include "ps1_library/sound_library.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_prefix.h"
#include "game_platform/prefix/sound_range.h"
#include "game_platform/prefix/spare_voices.h"
#include "game_platform/sound/game_music.h"
#include "game_platform/sound/game_sound.h"

#include "audio/sound_requests.h"
#include "audio/mixer.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <bit>
#include <cstdint>
#include <deque>
#include <memory>
#include <utility>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "audio_sequence_engine.h"
#include "ps1_libspu.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

constexpr int kChipVoiceCount = 24;
constexpr uint32_t kChipVoices = (1u << kChipVoiceCount) - 1;  // a bit for each

audio::SoundRequests* g_requests = nullptr;
audio::SampleStore* g_store = nullptr;
const audio::Mixer* g_mixer = nullptr;  // only asked what it still holds
uint32_t g_keyed = 0;         // _spu_keystat, the voices keyed on since SpuInit and not keyed off
uint32_t g_reverbVoices = 0;  // the voices the reverb takes, as the chip keeps them
uint64_t g_spareReverbVoices = 0;  // the mixer's voices past the chip's that the reverb takes

void apply_reverb_voices()
{
    if (g_requests) {
        g_requests->set_reverb_voices(g_reverbVoices | g_spareReverbVoices);
    }
}

// Samples decoded from banks the game stored over, kept while a voice may still play them
struct Dropped {
    std::shared_ptr<const audio::Sample> sample;
    uint64_t mark;  // the requests that may name it
};
std::vector<Dropped> g_dropped;

// Each voice in the game's own time, stepped once a game frame, so the key status the game reads back is the same
// with any sound device or none
struct TimedVoice {
    audio::Playback playback;
    uint16_t loudest = 0;  // the louder of its two volumes
    uint32_t start = 0;
};
TimedVoice g_voices[audio::kVoiceCount];
uint64_t g_refreshes = 0, g_samples = 0;

// The mixer takes Sound detail, and on Detailed the sound effects' voices are limited together
void send_sound_detail()
{
    if (g_requests) {
        g_requests->set_detailed(g_soundDetailed != 0);
        g_requests->set_limited_voices(g_soundDetailed ? ~((uint64_t(1) << AUDIO_FIRST_LOOPING_VOICE) - 1) : 0);
    }
}

void key_on(int number)
{
    TimedVoice& voice = g_voices[number];
    const std::shared_ptr<const audio::Sample> sample = g_store ? g_store->at(voice.start) : nullptr;
    voice.playback.key_on(sample.get());
    game_sound::note_voice('k', number, voice.start);
}

void send_key_on(uint64_t voices)
{
    for (int voice = 0; voice < audio::kVoiceCount; ++voice) {
        if (voices >> voice & 1) {
            g_requests->set_sample(voice, g_store->at(g_voices[voice].start).get());
        }
    }
    g_requests->key_on(voices);
}

int16_t g_cdVolume[2] = {0x7FFF, 0x7FFF};
int g_voicesSetting = 127;

void apply_cd_volume()
{
    if (g_requests) {
        g_requests->set_clip_volume(int16_t(g_cdVolume[0] * g_voicesSetting / 127),
                               int16_t(g_cdVolume[1] * g_voicesSetting / 127));
    }
}

// In the chip's units of 8 bytes, an address between them moved up to the next
uint32_t spu_address(unsigned long address)
{
    if (address & 7) {
        address = (address + 8) & ~7ul;
    }
    return uint32_t(address & 0x7FFF8);
}

// The voice settings the game gives. It mutes voices (both volumes, plain) and sets the volume mode alone, which
// writes nothing. For the staff roll's song it also sets a voice's pitch, start address and both envelope words as
// they are.
constexpr unsigned long kMuteMask = 0x03, kVolumeModeMask = 0x0C, kStreamVoiceMask = 0x60093;

bool used_mask(const char* call, unsigned long mask)
{
    if (mask == kMuteMask || mask == kVolumeModeMask || mask == kStreamVoiceMask) {
        return true;
    }
    SDL_Log("%s is given settings the game doesn't use (mask 0x%lX)", call, mask);
    return false;
}

void set_voice(int voice, const SpuVoiceAttr& settings)
{
    if (!g_requests || settings.mask == kVolumeModeMask) {
        return;
    }
    g_requests->set_volume(voice, uint16_t(settings.volume.left & 0x7FFF), uint16_t(settings.volume.right & 0x7FFF));
    if (settings.mask == kStreamVoiceMask) {
        SpuSetVoicePitch(voice, settings.pitch);
        SpuSetVoiceStartAddr(voice, settings.addr);
        g_voices[voice].playback.envelope.settings = audio::Envelope::from_chip(settings.adsr1, settings.adsr2);
        g_requests->set_envelope(voice, g_voices[voice].playback.envelope.settings);
    }
}

// The library's streaming (SpuSt, US 0x800554B4 to 0x80056624). Each time the voices have played a run, the next runs
// the game names go to them. A transfer is done at once and its callback comes at the next update_stream, as on the
// PS1. update_stream also counts the runs played in the game's time to find the chip's interrupt.
constexpr char kStreamStop = 2;  // SPU_ST_STOP, the voice status the game sets once the run it names is the last
constexpr long kStreamWrongStatus = -3, kStreamInvalidArgument = -2, kStreamNotAvailable = 0;

struct Stream {
    enum class State : uint8_t { kOff, kIdle, kPrepared, kPlaying };
    State state = State::kOff;
    SpuStEnv environment{};
    SpuStCallbackProc prepared = nullptr;
    SpuStCallbackProc transferred = nullptr;
    SpuStCallbackProc finished = nullptr;
    uint32_t run = 0;            // the bytes of a run, half the environment's size
    uint32_t preparedVoices = 0; // the voices whose first run went in, until their callback
    bool transferDone = false;   // SPU_ST_PLAY's transfer, until its callback
    uint32_t voices = 0;         // the voices it started
    uint32_t streaming = 0;      // the voices that take a new run at each interrupt
    uint32_t stopping = 0;       // the voices whose last run went in at the last interrupt
    uint32_t stoppedBefore = 0;  // and those of the interrupt before
    uint64_t runsPlayed = 0;     // by the voices since they started
    int watched = 0;             // the voice whose runs played are counted
};
Stream g_stream;

// The runs the game reads into its stream buffers, by the buffer's address, which the voices' data_addr names
struct SongPart {
    uintptr_t buffer;
    std::vector<uint8_t> bytes;
};
std::vector<SongPart> g_songParts;

// The song's runs on their way to the mixer, by voice, numbered as the mixer counts them
struct SongRuns {
    std::deque<std::unique_ptr<audio::SongRun>> runs;  // the runs from number `first` on
    uint64_t first = 0;
    uint64_t sent = 0;
    uint64_t start = 0;  // the mixer's number for the stream's first run
};
SongRuns g_songRuns[kChipVoiceCount];

uint32_t run_samples()
{
    return audio::samples_in(g_stream.run);
}

// The run of its song where the game's time has a voice of the stream, as the mixer numbers runs, and the place in it
// in 4096ths of a sample
std::pair<uint64_t, uint32_t> song_place(int number)
{
    const uint64_t position = g_voices[number].playback.position;
    const uint64_t played = (position >> 12) / run_samples();
    return {g_songRuns[number].start + played, uint32_t(position - ((played * run_samples()) << 12))};
}

// Lets go of the runs the mixer is done with, and sends those waiting while it has room for them
void send_song_runs(int number)
{
    SongRuns& song = g_songRuns[number];
    const uint64_t done = g_mixer->song_runs_done(number);
    for (; song.first < done; ++song.first) {
        song.runs.pop_front();
    }
    for (; song.sent < song.first + song.runs.size() && song.sent - done < audio::Mixer::kSongRuns; ++song.sent) {
        g_requests->add_song_run(number, song.runs[size_t(song.sent - song.first)].get());
    }
}

void reset_stream(Stream::State state)
{
    g_stream = Stream{};
    g_stream.state = state;
    for (SpuStVoiceAttr& voice : g_stream.environment.voice) {
        voice.status = SPU_ST_PLAY;
    }
}

void send_run(int number, const SpuStVoiceAttr& voice)
{
    if (!g_requests) {
        return;
    }
    std::vector<uint8_t> bytes(g_stream.run);
    for (const SongPart& part : g_songParts) {
        if (part.buffer == voice.data_addr) {
            std::copy_n(part.bytes.begin(), std::min(part.bytes.size(), bytes.size()), bytes.begin());
        }
    }
    g_songRuns[number].runs.push_back(std::make_unique<audio::SongRun>(std::move(bytes)));
    send_song_runs(number);
}

// A voice the game has stopped sends its last run and leaves the streaming ones, and its status goes back to
// SPU_ST_PLAY
void send_runs()
{
    Stream& s = g_stream;
    for (int number = 0; number < kChipVoiceCount; ++number) {
        const uint32_t bit = 1u << number;
        if (!(s.streaming & bit)) {
            continue;
        }
        SpuStVoiceAttr& voice = s.environment.voice[number];
        const bool last = voice.status == kStreamStop;
        if (last) {
            s.streaming &= ~bit;
            s.stopping |= bit;
            if (voice.last_size != 0) {
                SDL_Log("The sound library's stream is given a last size, which the game never gives");
            }
        }
        send_run(number, voice);
        if (last) {
            voice.status = SPU_ST_PLAY;
        }
    }
    s.watched = std::countr_zero(s.streaming ? s.streaming : s.stopping);
}

// The chip's interrupt. Once no voice streams the stream has finished, and the stopped voices play their last runs,
// which they don't finish before the game keys them off.
void stream_interrupt()
{
    Stream& s = g_stream;
    if (!s.streaming) {
        const uint32_t voices = s.stopping;
        s.state = Stream::State::kIdle;
        s.stopping = s.stoppedBefore = 0;
        if (s.finished && voices) {
            s.finished(voices, SPU_ST_FINAL);
        }
        return;
    }
    if (s.finished && s.stoppedBefore) {
        s.finished(s.stoppedBefore, SPU_ST_PLAY);
    }
    s.stoppedBefore = s.stopping;
    s.stopping = 0;
    send_runs();
    if (s.transferred && s.streaming) {
        s.transferred(s.streaming, SPU_ST_PLAY);
    }
}

}  // namespace

namespace sound_library {

void connect(audio::SoundRequests* requests, audio::SampleStore* store, const audio::Mixer* mixer)
{
    g_requests = requests;
    g_store = store;
    g_mixer = mixer;
    apply_cd_volume();
    send_sound_detail();
}

void send()
{
    if (!g_requests) {
        return;
    }
    for (int number = 0; number < kChipVoiceCount; ++number) {
        if (!g_songRuns[number].runs.empty()) {
            send_song_runs(number);
        }
    }
    g_requests->send();
    std::erase_if(g_dropped, [](const Dropped& dropped) {
        return dropped.sample.use_count() == 1 && g_requests->taken(dropped.mark) &&
               !g_mixer->plays(dropped.sample.get());
    });
}

void set_voices_setting(int volume)
{
    g_voicesSetting = volume < 0 ? 0 : volume > 127 ? 127 : volume;
    apply_cd_volume();
}

void update_stream()
{
    Stream& s = g_stream;
    if (s.preparedVoices) {
        const uint32_t voices = s.preparedVoices;
        s.preparedVoices = 0;
        if (s.prepared) {
            s.prepared(voices, SPU_ST_PREPARE);
        }
    }
    if (s.transferDone) {
        s.transferDone = false;
        if (s.transferred && s.streaming) {
            s.transferred(s.streaming, SPU_ST_PLAY);
        }
    }
    if (s.state != Stream::State::kPlaying || s.watched >= kChipVoiceCount) {
        return;
    }
    const uint64_t played = (g_voices[s.watched].playback.position >> 12) / run_samples();
    if (played > s.runsPlayed) {
        s.runsPlayed = played;
        stream_interrupt();
        for (int number = 0; g_requests && number < kChipVoiceCount; ++number) {
            if ((s.voices >> number) & 1) {
                g_requests->set_song_run(number, song_place(number).first);
            }
        }
    }
}

void put_song_in_game_time()
{
    const Stream& s = g_stream;
    for (int number = 0; g_requests && s.state == Stream::State::kPlaying && number < kChipVoiceCount; ++number) {
        if ((s.voices >> number) & 1) {
            const auto [run, position] = song_place(number);
            g_requests->put_song(number, run, position);
        }
    }
}

void keep_song_part(uintptr_t buffer, const uint8_t* bytes, size_t size)
{
    auto part = std::find_if(g_songParts.begin(), g_songParts.end(),
                             [&](const SongPart& kept) { return kept.buffer == buffer; });
    if (part == g_songParts.end()) {
        part = g_songParts.insert(part, {buffer, {}});
    }
    if (part->bytes.size() < size) {
        part->bytes.resize(size);
    }
    std::copy_n(bytes, size, part->bytes.begin());
}

void advance(int refreshes)
{
    g_refreshes += uint64_t(refreshes);
    const uint64_t due = uint64_t(double(g_refreshes) * audio::kSampleRate / GAME_REFRESH_RATE);
    for (TimedVoice& voice : g_voices) {
        voice.playback.pass(due - g_samples);
    }
    g_samples = due;
}

uint64_t samples()
{
    return g_samples;
}

}  // namespace sound_library

extern "C" {

void StoreSoundSamples(uint32_t address, const void* samples, uint32_t bytes)
{
    if (!g_store) {
        return;
    }
    for (std::shared_ptr<const audio::Sample>& sample : g_store->store(address, samples, bytes)) {
        g_dropped.push_back({std::move(sample), g_requests ? g_requests->mark() : 0});
    }
    game_music::samples_stored();
}

void SpuInit(void)
{
    g_keyed = 0;
    g_reverbVoices = 0;
    for (int voice = 0; voice < kChipVoiceCount; ++voice) {
        g_voices[voice].playback.envelope.stop();
    }
    if (g_requests) {
        g_requests->silence(kChipVoices);
        g_requests->set_reverb_voices(0);
        g_requests->set_reverb_enabled(false);
    }
}

void SpuQuit(void) {}

long SpuSetTransferMode(long mode)
{
    return mode;
}

long SpuReserveReverbWorkArea(long enabled)
{
    return enabled;
}

long SpuIsTransferCompleted(long)
{
    return 1;
}

// The main volume (mask bits 0x01 and 0x02) is plain with the volume modes 0 the game gives (0x04, 0x08), the CD
// volume (0x40, 0x80) is written as it is, and the CD input is always mixed (0x200)
void SpuSetCommonAttr(SpuCommonAttr* settings)
{
    const unsigned long mask = settings->mask;
    if (g_requests && (mask == 0 || (mask & 0x03))) {
        g_requests->set_main_volume(uint16_t(settings->mvol.left & 0x7FFF), uint16_t(settings->mvol.right & 0x7FFF));
    }
    if (mask == 0 || (mask & 0x40)) {
        g_cdVolume[0] = settings->cd.volume.left;
    }
    if (mask == 0 || (mask & 0x80)) {
        g_cdVolume[1] = settings->cd.volume.right;
    }
    apply_cd_volume();
}

void SpuSetKey(long enabled, unsigned long voices)
{
    const uint32_t chosen = uint32_t(voices & kChipVoices);
    if (enabled != 0 && enabled != 1) {
        return;
    }
    for (int voice = 0; voice < kChipVoiceCount; ++voice) {
        if (!((chosen >> voice) & 1)) {
            continue;
        }
        if (enabled == 1) {
            key_on(voice);
        } else {
            g_voices[voice].playback.envelope.key_off();
        }
    }
    if (enabled == 1) {
        // With Sound detail on Detailed the objects' own voices play the effects, so the game's channels stay
        // silent here, except a sample that repeats, which the game stops, and the music below 16
        uint32_t unheard = 0;
        for (int voice = 2; voice < kChipVoiceCount && g_soundDetailed && g_store; ++voice) {
            if (((chosen >> voice) & 1) && !g_store->at(g_voices[voice].start)->repeats) {
                unheard |= 1u << voice;
            }
        }
        g_keyed |= chosen;
        if (g_requests) {
            g_requests->silence(unheard & 0xFF0000);
            send_key_on(chosen & ~unheard);
        }
    } else {
        g_keyed &= ~chosen;
        if (g_requests) {
            g_requests->key_off(chosen);
        }
        ReleaseSpareVoices(chosen);
    }
}

// 1 for a voice keyed on whose envelope sounds, 3 keyed on and silent, 2 keyed off and still sounding, 0 neither
long SpuRGetAllKeysStatus(long first, long last, char* status)
{
    if (first < 0) {
        first = 0;
    }
    if (first >= kChipVoiceCount) {
        return -3;
    }
    if (last >= kChipVoiceCount) {
        last = kChipVoiceCount - 1;
    }
    if (last < 0 || last < first) {
        return -3;
    }
    for (long voice = first; voice <= last; ++voice) {
        const bool keyed = (g_keyed >> voice) & 1;
        const bool sounding = g_voices[voice].playback.envelope.level != 0;
        status[voice] = char(keyed ? (sounding ? 1 : 3) : (sounding ? 2 : 0));
    }
    return 0;
}

void SpuSetVoiceVolume(int voice, short left, short right)
{
    g_voices[voice].loudest = uint16_t(std::max(left & 0x7FFF, right & 0x7FFF));
    if (g_requests) {
        g_requests->set_volume(voice, uint16_t(left & 0x7FFF), uint16_t(right & 0x7FFF));
    }
}

void SpuSetVoicePitch(int voice, unsigned short pitch)
{
    g_voices[voice].playback.pitch = pitch;
    if (g_requests) {
        g_requests->set_pitch(voice, pitch);
    }
}

void SpuSetVoiceStartAddr(int voice, unsigned long address)
{
    g_voices[voice].start = spu_address(address);
}

// A rate of 7 bits is a shift of 5 bits above a step of 2. Of the library's modes only 5 (exponential, increasing)
// and 7 (exponential, decreasing) are exponential, and a sustain increases with mode 1 or 5.
void SpuSetVoiceADSRAttr(int voice, unsigned short attack, unsigned short decay, unsigned short sustain,
                         unsigned short release, unsigned short sustain_level, long attack_mode, long sustain_mode,
                         long release_mode)
{
    audio::Envelope::Settings& s = g_voices[voice].playback.envelope.settings;
    s.attack_shift = uint8_t((attack >> 2) & 0x1F);
    s.attack_step = uint8_t(attack & 3);
    s.attack_exponential = attack_mode == 5;
    s.decay_shift = uint8_t(decay & 0x0F);
    s.sustain_level = uint8_t(sustain_level & 0x0F);
    s.sustain_shift = uint8_t((sustain >> 2) & 0x1F);
    s.sustain_step = uint8_t(sustain & 3);
    s.sustain_exponential = sustain_mode == 5 || sustain_mode == 7;
    s.sustain_decreasing = sustain_mode != 1 && sustain_mode != 5;
    s.release_shift = uint8_t(release & 0x1F);
    s.release_exponential = release_mode == 7;
    if (g_requests) {
        g_requests->set_envelope(voice, s);
    }
}

void SpuSetVoiceAttr(SpuVoiceAttr* settings)
{
    if (!used_mask("SpuSetVoiceAttr", settings->mask)) {
        return;
    }
    for (int voice = 0; voice < kChipVoiceCount; ++voice) {
        if ((settings->voice >> voice) & 1) {
            set_voice(voice, *settings);
        }
    }
}

void SpuNSetVoiceAttr(int voice, SpuVoiceAttr* settings)
{
    if (used_mask("SpuNSetVoiceAttr", settings->mask)) {
        set_voice(voice, *settings);
    }
}

long SpuSetReverb(long enabled)
{
    if (g_requests) {
        g_requests->set_reverb_enabled(enabled != 0);
    }
    return enabled;
}

// The game sets only mode 3 of the 10, the medium studio, which is the mixer's reverb. Setting a mode (0x100 asks for
// the work area to be cleared) puts the depth to 0; without the mode bit, the depth bits set the depth.
long SpuSetReverbModeParam(SpuReverbAttr* settings)
{
    const unsigned long mask = settings->mask;
    const long mode = settings->mode & ~0x100l;
    if (mode < 0 || mode > 9) {
        return -1;
    }
    if (mask & 0x18) {
        SDL_Log("SpuSetReverbModeParam is given a delay or feedback, which the game doesn't use");
    }
    if (mask == 0 || (mask & 0x01)) {
        if (mode != 3) {
            SDL_Log("SpuSetReverbModeParam is given mode %ld, which the game doesn't use", mode);
        }
        if (g_requests) {
            g_requests->set_reverb_volume(0, 0);
        }
        return 0;
    }
    if (g_requests && (mask & 0x06)) {
        g_requests->set_reverb_volume((mask & 0x02) ? settings->depth.left : 0,
                                      (mask & 0x04) ? settings->depth.right : 0);
    }
    return 0;
}

long SpuClearReverbWorkArea(long)
{
    if (g_requests) {
        g_requests->clear_reverb();
    }
    return 0;
}

void SpuSetReverbModeDepth(short left, short right)
{
    if (g_requests) {
        g_requests->set_reverb_volume(left, right);
    }
}

// 1 adds the voices, 0 takes them out and 8 replaces the set; any other value changes nothing
unsigned long SpuSetReverbVoice(long enabled, unsigned long voices)
{
    const uint32_t chosen = uint32_t(voices & kChipVoices);
    if (enabled == 1) {
        g_reverbVoices |= chosen;
    } else if (enabled == 0) {
        g_reverbVoices &= ~chosen;
    } else if (enabled == 8) {
        g_reverbVoices = chosen;
    }
    apply_reverb_voices();
    return g_reverbVoices;
}

SpuStEnv* SpuStInit(long)
{
    reset_stream(Stream::State::kIdle);
    return &g_stream.environment;
}

long SpuStQuit(void)
{
    if (g_stream.state != Stream::State::kIdle) {
        return kStreamWrongStatus;
    }
    reset_stream(Stream::State::kOff);
    return SPU_ST_ACCEPT;
}

// SPU_ST_PREPARE sends each voice's first run. SPU_ST_PLAY (or 5) then starts the voices and sends their second runs.
long SpuStTransfer(long mode, unsigned long channels)
{
    Stream& s = g_stream;
    const uint32_t voices = uint32_t(channels & kChipVoices);
    if (s.state == Stream::State::kOff) {
        return kStreamNotAvailable;
    }
    if (!voices || mode < SPU_ST_PREPARE || mode > SPU_ST_PLAY) {
        return kStreamInvalidArgument;
    }
    const Stream::State needed = mode == SPU_ST_PREPARE ? Stream::State::kIdle : Stream::State::kPrepared;
    if (s.state != needed) {
        if (s.state == Stream::State::kPlaying) {
            SDL_Log("The sound library's stream is asked to take more voices while it plays");
        }
        return kStreamWrongStatus;
    }
    if (mode == SPU_ST_PREPARE) {
        s.run = uint32_t(s.environment.size) >> 1;
        for (int number = 0; number < kChipVoiceCount; ++number) {
            if ((voices >> number) & 1) {
                g_songRuns[number].start = g_songRuns[number].first + g_songRuns[number].runs.size();
                send_run(number, s.environment.voice[number]);
            }
        }
        s.state = Stream::State::kPrepared;
        s.preparedVoices = voices;
        return SPU_ST_ACCEPT;
    }
    s.state = Stream::State::kPlaying;
    SpuSetKey(1, voices);
    // The song's voices play on as long as runs come
    for (int number = 0; number < kChipVoiceCount; ++number) {
        if ((voices >> number) & 1) {
            g_voices[number].playback.length = 0;
        }
    }
    s.voices = s.streaming = voices;
    s.runsPlayed = 0;
    send_runs();
    s.transferDone = true;
    return SPU_ST_ACCEPT;
}

SpuStCallbackProc SpuStSetPreparationFinishedCallback(SpuStCallbackProc callback)
{
    return std::exchange(g_stream.prepared, callback);
}

SpuStCallbackProc SpuStSetTransferFinishedCallback(SpuStCallbackProc callback)
{
    return std::exchange(g_stream.transferred, callback);
}

SpuStCallbackProc SpuStSetStreamFinishedCallback(SpuStCallbackProc callback)
{
    return std::exchange(g_stream.finished, callback);
}

int MixerVoiceSounding(int voice)
{
    return g_voices[voice].playback.envelope.level != 0;
}

int MixerVoiceLevel(int voice)
{
    return g_voices[voice].playback.envelope.level * g_voices[voice].loudest;
}

// At the start address the chip takes, as SpuSetVoiceStartAddr gives it
int MixerSampleRepeats(uint32_t address)
{
    return g_store && g_store->at(spu_address(address))->repeats;
}

void MixerUseSoundDetail(void)
{
    send_sound_detail();
}

void MixerStartSpareVoice(int voice, int reverb)
{
    const uint64_t bit = uint64_t(1) << voice;
    if (reverb) {
        g_spareReverbVoices |= bit;
    } else {
        g_spareReverbVoices &= ~bit;
    }
    apply_reverb_voices();
    key_on(voice);
    if (g_requests) {
        send_key_on(bit);
    }
}

void MixerTuneSpareVoice(int voice, int thousandths)
{
    SpuSetVoicePitch(voice, static_cast<unsigned short>(g_voices[voice].playback.pitch * (1000 + thousandths) / 1000));
}

void MixerStopSpareVoice(int voice)
{
    g_voices[voice].playback.envelope.stop();
    if (g_requests) {
        g_requests->silence(uint64_t(1) << voice);
    }
}

void MixerReleaseSpareVoice(int voice)
{
    g_voices[voice].playback.envelope.key_off();
    if (g_requests) {
        g_requests->key_off(uint64_t(1) << voice);
    }
}

void MixerNote(const char* format, ...)
{
    char text[64];
    va_list values;
    va_start(values, format);
    std::vsnprintf(text, sizeof(text), format, values);
    va_end(values);
    game_sound::note_text(text);
}

void MixerMuffleVoice(int voice, float highestPitch)
{
    if (g_requests) {
        g_requests->set_muffling(voice, highestPitch);
    }
}

}  // extern "C"
