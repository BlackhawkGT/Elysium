#pragma once
// Decodes CD-ROM XA ADPCM, the PS1's sound streamed from the disc, which the game uses for the cutscene voices.
// It works on the imported XA files, which keep whole 2336-byte sectors.
#include <cstdint>
#include <vector>

namespace xa {

constexpr int kSectorSize = 2336;           // as the data folder stores them, an 8-byte subheader and 2328 bytes
constexpr int kSamplesPerSector = 18 * 8 * 28;  // 4032 mono samples, or 2016 left/right pairs

struct SectorInfo {
    uint8_t file = 0;
    uint8_t channel = 0;
    bool audio = false;        // an audio sector (the others are data or empty)
    bool end_of_clip = false;  // the last sector of a clip on this channel
    bool stereo = false;
    bool eight_bit = false;    // 8-bit samples, allowed by the format but not used by this game
    int sample_rate = 37800;
};
SectorInfo read_subheader(const uint8_t* sector);

// The two previous samples of each side, carried from one sector to the next within a clip
struct DecoderState {
    int previous[2] = {0, 0};
    int before_previous[2] = {0, 0};
};

// Decodes one 4-bit audio sector into 16-bit samples (left/right pairs when stereo). Returns the sample frames
// written, 4032 for mono and 2016 for stereo, or 0 for a sector it can't decode (not audio, or 8-bit).
int decode_sector(const uint8_t* sector, DecoderState& state, int16_t* out);

// Brings a clip from 37800 or 18900 Hz to the sound chip's 44100 Hz through the CD drive's filter, in whole numbers.
// psx-spx gives no 18900 Hz table, so that one is the 37800 Hz table read over twice the time.
class RateConversion {
public:
    explicit RateConversion(int sample_rate) : rate_(sample_rate) {}
    // Adds the 44100 Hz pairs the new pair gives to `out`
    void add(int16_t left, int16_t right, std::vector<float>& out);

private:
    void put(int16_t left, int16_t right);
    // The pair from the ring through `count` weights, the first or the last for the newest pair
    void give(const int16_t* weights, int count, bool newest_first, std::vector<float>& out) const;

    int rate_;
    int16_t ring_[2][32] = {};  // the last pairs taken, at the clip's own rate
    int newest_ = 0;
    int taken_ = 0;             // at 37800 Hz, the pairs taken since the last 7 given (6 give 7)
    int sevenths_ = 6;          // at 18900 Hz, where the next pair given lies after the newest one taken, in 7ths
};

}  // namespace xa
