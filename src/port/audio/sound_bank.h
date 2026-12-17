#pragma once
// A sound bank from the game's files (chunk types 5 and 14), with the instruments the music and sound effects play.
// Each instrument has room for 16 tones of 20 bytes, each a sample with its notes, volume, pan, tuning and envelope.
#include "platform/disc_container.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sound_bank {

constexpr size_t kInstrumentBytes = 8, kToneBytes = 20;

struct Tone {
    uint32_t sample = 0;      // where its sample starts in the bank's sample area, in bytes
    uint8_t priority = 0;
    bool reverb = false;      // the tone takes part in the area's reverb
    uint8_t volume = 127;
    uint8_t pan = 64;         // 0 left, 64 center, 127 right
    uint8_t center_note = 60; // the note that plays the sample at 44100 Hz
    uint8_t fine_tune = 0;    // added to the note, in 1/128 of a semitone
    uint8_t lowest_note = 0;  // the notes the tone plays
    uint8_t highest_note = 127;
    uint8_t bend_down = 0;    // pitch bend range in semitones
    uint8_t bend_up = 0;
    uint16_t envelope1 = 0;   // the sound chip's two envelope settings
    uint16_t envelope2 = 0;
};

struct Instrument {
    uint8_t volume = 127;
    uint8_t pan = 64;
    std::vector<Tone> tones;
};

struct Bank {
    uint8_t volume = 127;
    uint8_t pan = 64;
    std::vector<Instrument> instruments;
    std::vector<uint8_t> samples;  // PS1 ADPCM
};

// Reads a sound bank chunk (as disc_container::read_chunks unpacks it)
bool read(const disc_container::Chunk& chunk, Bank& bank, std::string& error);
// One of the table's tones from its 20 bytes
Tone read_tone(const uint8_t* bytes);

}  // namespace sound_bank
