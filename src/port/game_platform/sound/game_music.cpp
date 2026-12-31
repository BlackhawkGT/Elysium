// The game's music, below StartMusic (US 0x8001E09C), played on the music's voices of the mixer. Each tune is read
// once into a score, whose last step ends it on the game's frames, since the game reads its end from
// g_playingStreamChannels.
#include "game_platform/sound/game_music.h"

#include "audio/sound_requests.h"
#include "audio/music.h"
#include "audio/sound_bank.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_prefix.h"
#include "ps1_library/sound_library.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "audio_data.h"
#include "audio_sample_records.h"
#include "audio_sequence_engine.h"
#include "audio_state.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_hardware.h"
#include "main_resource_release.h"
#include "main_tables.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

constexpr int kChannels = music::VoicePool::kTunes;
// How many steps the PS1's music timer takes a second (music.h)
constexpr double kStepsPerSecond = 44100.0 * 6 / music::kSixthsPerStep;

struct Channel {
    std::shared_ptr<const music::Tune> tune;  // what the sound plays, or played last
    bool in_game = false;     // the game's tune plays, until it ends or the game stops it
    uint64_t first_step = 0;  // the music timer's step it started at
    uint16_t layer_tracks = 0;  // the tracks that follow another channel's level (StartStreamWithFadeIn)
    int layer_channel = -1;
    int setting = -1, level = -1;  // what the sound's volume was last set to
    int layer_level = -1;          // and its layer's level
};

audio::SoundRequests* g_requests = nullptr;
audio::SampleStore* g_store = nullptr;
std::array<Channel, kChannels> g_channels;
int g_mono = -1;  // the mono setting the sound last got
uint64_t g_refreshes = 0, g_steps = 0;

// The bank's instruments as the game's loader leaves them, their samples already handed to the sound
void read_bank(int source, sound_bank::Bank& bank)
{
    const SoundBankRecord& source_bank = g_soundBanks[source];
    const auto* instruments = static_cast<const SampleBankRecord*>(source_bank.data);
    bank.volume = source_bank.volume;
    bank.instruments.assign(instruments ? source_bank.instrumentCount : 0, {});
    for (size_t i = 0; i < bank.instruments.size(); ++i) {
        sound_bank::Instrument& instrument = bank.instruments[i];
        instrument.volume = instruments[i].volume;
        instrument.pan = instruments[i].pan;
        for (int t = 0; t < std::min<int>(instruments[i].sampleCount, 16); ++t) {
            const SoundSample& s = instruments[i].samples[t];
            sound_bank::Tone tone;
            tone.sample = s.address;
            tone.priority = s.priority;
            tone.reverb = (s.reverb & 4) != 0;
            tone.volume = s.volume;
            tone.pan = s.pan;
            tone.center_note = s.baseNote;
            tone.fine_tune = s.fineTune;
            tone.lowest_note = s.minimumNote;
            tone.highest_note = s.maximumNote;
            tone.bend_down = s.pitchBendDown;
            tone.bend_up = s.pitchBendUp;
            tone.envelope1 = s.adsr1;
            tone.envelope2 = s.adsr2;
            instrument.tones.push_back(tone);
        }
    }
}

// The sound lets go of the channel's tune once it has taken the requests written so far, so the request that replaces
// the tune is written first
void let_go(Channel& channel)
{
    if (g_requests) {
        g_requests->keep(std::move(channel.tune));
    }
    channel.tune.reset();
}

StreamCommandVoice* start(int number, const void* header, int source, int mode, int layer_tracks, int layer_channel)
{
    g_playingStreamChannels |= 1u << number;
    const auto* bytes = static_cast<const uint8_t*>(header);
    const std::span<const uint8_t> tune_bytes(bytes, *static_cast<const uint32_t*>(header));
    const int voices = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
    auto score = std::make_shared<music::Score>();
    std::string error;
    const bool read = score->read(tune_bytes, mode != 0, error);
    if (!read) {
        SDL_Log("The tune on music channel %d can't be played: %s", number, error.c_str());
    }
    Channel& channel = g_channels[size_t(number)];
    channel.layer_tracks = uint16_t(layer_tracks);
    channel.layer_channel = layer_channel;
    channel.setting = channel.level = -1;
    channel.layer_level = 0x3FFF;
    channel.in_game = read;
    channel.first_step = g_steps;
    std::shared_ptr<music::Tune> tune;
    if (read) {
        auto bank = std::make_shared<sound_bank::Bank>();
        read_bank(source, *bank);
        tune = std::make_shared<music::Tune>();
        tune->score = std::move(score);
        tune->bank = std::move(bank);
        if (g_store) {
            tune->find_samples(*g_store, 0);
        }
    }
    if (g_requests) {
        if (read) {
            g_requests->start_tune(number, tune.get(), voices);
        } else {
            g_requests->stop_tune(number);
        }
        g_requests->set_tune_layer(number, uint16_t(layer_tracks), 16383);
    }
    let_go(channel);
    channel.tune = std::move(tune);
    return &g_streamChannels[number];
}

// As the PS1's music ends a tune that doesn't start over (ReadSequenceMetaEvent and StopSequenceChannelVoices, US
// 0x80021ED8 and 0x80021278)
void end_tune(int number)
{
    const uint32_t bit = 1u << number;
    g_playingStreamChannels &= ~bit;
    if (g_audioChannelFades[number].active) {
        g_audioChannelFades[number].active = 0;
        g_audioFadeStatus |= bit;
    }
    g_audioState.channelLevels[number] = 0;
}

// Sends the volumes the game sets while its tunes play, when they change
void send_levels()
{
    for (int n = 0; n < kChannels; ++n) {
        Channel& channel = g_channels[size_t(n)];
        // Only while the game's tune plays, since its end sets the level to 0 while the sound plays its last notes out
        if (!channel.in_game) {
            continue;
        }
        const int setting = g_audioState.musicVolume, level = g_audioState.channelLevels[n];
        if (setting != channel.setting || level != channel.level) {
            g_requests->set_tune_volume(n, setting, level);
            channel.setting = setting;
            channel.level = level;
        }
        if (channel.layer_channel >= 0 && g_audioState.channelLevels[channel.layer_channel] != channel.layer_level) {
            channel.layer_level = g_audioState.channelLevels[channel.layer_channel];
            g_requests->set_tune_layer(n, channel.layer_tracks, channel.layer_level);
        }
    }
    const int mono = g_gameplayState.monoSound != 0;
    if (mono != g_mono) {
        g_requests->set_mono(mono != 0);
        g_mono = mono;
    }
}

}  // namespace

namespace game_music {

void connect(audio::SoundRequests* requests, audio::SampleStore* store)
{
    g_requests = requests;
    g_store = store;
    g_mono = -1;
}

void samples_stored()
{
    if (!g_requests) {
        return;
    }
    for (int n = 0; n < kChannels; ++n) {
        Channel& channel = g_channels[size_t(n)];
        if (!channel.tune) {
            continue;
        }
        auto again = std::make_shared<music::Tune>();
        again->score = channel.tune->score;
        again->bank = channel.tune->bank;
        again->find_samples(*g_store, 0);
        if (again->samples == channel.tune->samples) {
            continue;
        }
        g_requests->change_tune(n, again.get());
        let_go(channel);
        channel.tune = std::move(again);
    }
}

}  // namespace game_music

extern "C" {

// Where StartMusic hands a tune on (US 0x80020E40 and 0x80020FB8). The rest of the game reads only the bit of the
// channel's command.
StreamCommandVoice* StartStreamChannel(int channel, void* bank, int source, int mode)
{
    return start(channel, bank, source, mode, 0, -1);
}

StreamCommandVoice* StartStreamWithFadeIn(int channel, void* bank, int source, int mode, int fadeTrackMask,
                                          int fadeChannel)
{
    return start(channel, bank, source, mode, fadeTrackMask, fadeChannel);
}

// The PS1's timer for the music (US 0x8001D714 and 0x8001D798). AdvanceMusic keeps the time here.
void InitializeAudioTimer(void) {}
void StopAudioTimer(void) {}

void AdvanceMusic(int refreshes)
{
    for (int n = 0; n < kChannels; ++n) {
        Channel& channel = g_channels[size_t(n)];
        // The game stopped it (StopAudioChannel)
        if (channel.in_game && !(g_playingStreamChannels & 1u << n)) {
            channel.in_game = false;
            if (g_requests) {
                g_requests->stop_tune(n);
            }
        }
    }
    g_refreshes += uint64_t(refreshes);
    const uint64_t due = uint64_t(double(g_refreshes) * kStepsPerSecond / GAME_REFRESH_RATE);
    for (; g_steps < due; ++g_steps) {
        for (int n = 0; n < kChannels; ++n) {
            Channel& channel = g_channels[size_t(n)];
            if (channel.in_game && g_steps - channel.first_step + 1 == channel.tune->score->end_step()) {
                channel.in_game = false;
                end_tune(n);
            }
        }
    }
    if (g_requests) {
        send_levels();
    }
    sound_library::advance(refreshes);
}

}  // extern "C"
