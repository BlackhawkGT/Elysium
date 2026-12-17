#include "audio/sound_bank.h"

#include "platform/ps1_numbers.h"

#include <algorithm>

namespace sound_bank {
namespace {

constexpr size_t kTonesPerInstrument = 16;

}  // namespace

Tone read_tone(const uint8_t* bytes)
{
    Tone tone;
    tone.sample = read_u32(bytes);
    tone.priority = bytes[4];
    tone.reverb = (bytes[5] & 4) != 0;
    tone.volume = bytes[6];
    tone.pan = bytes[7];
    tone.center_note = bytes[8];
    tone.fine_tune = bytes[9];
    tone.lowest_note = bytes[10];
    tone.highest_note = bytes[11];
    tone.bend_down = bytes[12];
    tone.bend_up = bytes[13];
    tone.envelope1 = read_u16(bytes + 14);
    tone.envelope2 = read_u16(bytes + 16);
    return tone;
}

bool read(const disc_container::Chunk& chunk, Bank& bank, std::string& error)
{
    if (chunk.type != disc_container::kSoundBank5 && chunk.type != disc_container::kSoundBank14) {
        error = "not a sound bank";
        return false;
    }
    const uint8_t* header = chunk.header.data();
    const uint32_t table_bytes = read_u32(header + 0x14);
    const size_t count = read_u16(header + 0x1C);
    if (table_bytes != count * (kInstrumentBytes + kTonesPerInstrument * kToneBytes) || table_bytes > chunk.data.size()) {
        error = "the sound bank's instrument table doesn't have the expected size";
        return false;
    }
    bank.volume = header[0x1E];
    bank.pan = header[0x1F];
    bank.instruments.assign(count, {});
    for (size_t i = 0; i < count; ++i) {
        const uint8_t* instrument_bytes = chunk.data.data() + i * kInstrumentBytes;
        Instrument& instrument = bank.instruments[i];
        instrument.volume = instrument_bytes[1];
        instrument.pan = instrument_bytes[3];
        const size_t tones = std::min<size_t>(instrument_bytes[0], kTonesPerInstrument);
        for (size_t t = 0; t < tones; ++t) {
            const uint8_t* e = chunk.data.data() + count * kInstrumentBytes + (i * kTonesPerInstrument + t) * kToneBytes;
            instrument.tones.push_back(read_tone(e));
        }
    }
    bank.samples.assign(chunk.data.begin() + table_bytes, chunk.data.end());
    return true;
}

}  // namespace sound_bank
