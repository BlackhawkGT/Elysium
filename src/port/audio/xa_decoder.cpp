#include "audio/xa_decoder.h"

#include "audio/samples.h"

#include <algorithm>

namespace xa {
namespace {

// The CD drive's filter at 37800 Hz in 32768ths, from psx-spx's "25-point Zigzag Interpolation"
// (https://problemkaputt.de/psxspx-cdrom-xa-audio-adpcm-compression.htm), a row for each of the 7 pairs that 6 give,
// the first weight for the newest pair. Rows 3, 4 and 6 are built as mirrors of rows 1, 0 and 5, since the printed
// row 4 is two values off its mirror.
struct Weights37800 {
    int16_t weight[7][29];
};
constexpr Weights37800 weights_for_37800()
{
    Weights37800 t = {{
        {0, 0, 0, 0, 0, -0x0002, 0x000A, -0x0022, 0x0041, -0x0054, 0x0034, 0x0009, -0x010A, 0x0400, -0x0A78, 0x234C,
         0x6794, -0x1780, 0x0BCD, -0x0623, 0x0350, -0x016D, 0x006B, 0x000A, -0x0010, 0x0011, -0x0008, 0x0003, -0x0001},
        {0, 0, 0, -0x0002, 0, 0x0003, -0x0013, 0x003C, -0x004B, 0x00A2, -0x00E3, 0x0132, -0x0043, -0x0267, 0x0C9D,
         0x74BB, -0x11B4, 0x09B8, -0x05BF, 0x0372, -0x01A8, 0x00A6, -0x001B, 0x0005, 0x0006, -0x0008, 0x0003, -0x0001,
         0},
        {0, 0, -0x0001, 0x0003, -0x0002, -0x0005, 0x001F, -0x004A, 0x00B3, -0x0192, 0x02B1, -0x039E, 0x04F8, -0x05A6,
         0x7939, -0x05A6, 0x04F8, -0x039E, 0x02B1, -0x0192, 0x00B3, -0x004A, 0x001F, -0x0005, -0x0002, 0x0003, -0x0001,
         0, 0},
        {},
        {},
        {0x0002, -0x0008, 0x0010, -0x0023, 0x002B, 0x001A, -0x00EB, 0x027B, -0x0548, 0x0AFA, -0x16FA, 0x53E0, 0x3C07,
         -0x1249, 0x080E, -0x0347, 0x015B, -0x0044, -0x0017, 0x0046, -0x0023, 0x0011, -0x0005, 0, 0, 0, 0, 0, 0},
        {},
    }};
    // Row 6 mirrors only row 5's first 23 weights
    for (int i = 0; i < 29; ++i) {
        t.weight[3][i] = t.weight[1][28 - i];
        t.weight[4][i] = t.weight[0][28 - i];
        t.weight[6][i] = i <= 22 ? t.weight[5][22 - i] : 0;
    }
    return t;
}
constexpr Weights37800 kFrom37800 = weights_for_37800();

// At 18900 Hz a pair is given every 3/7 of a pair taken, with a row for where it lies after the newest pair in 7ths,
// the last weight for the newest pair. Row r is the 25 weights of the 37800 Hz row r - 1 (row 6 for row 0) around its
// largest, so the same filter spans twice the time.
struct Weights18900 {
    int16_t weight[7][25];
};
constexpr Weights18900 weights_for_18900()
{
    Weights18900 t = {};
    for (int r = 0; r < 7; ++r) {
        const int16_t* row = kFrom37800.weight[(r + 6) % 7];
        int largest = 0;
        for (int i = 1; i < 29; ++i) {
            largest = row[i] > row[largest] ? i : largest;
        }
        for (int k = 0; k < 25; ++k) {
            const int i = largest - 12 + k;
            t.weight[r][k] = i >= 0 && i < 29 ? row[i] : 0;
        }
    }
    return t;
}
constexpr Weights18900 kFrom18900 = weights_for_18900();

}  // namespace

SectorInfo read_subheader(const uint8_t* sector)
{
    SectorInfo info;
    info.file = sector[0];
    info.channel = sector[1];
    const uint8_t submode = sector[2], coding = sector[3];
    info.audio = (submode & 0x04) != 0;
    info.end_of_clip = (submode & 0x80) != 0;
    info.stereo = (coding & 0x03) == 1;
    info.sample_rate = (coding & 0x0C) ? 18900 : 37800;
    info.eight_bit = (coding & 0x30) != 0;
    return info;
}

int decode_sector(const uint8_t* sector, DecoderState& state, int16_t* out)
{
    const SectorInfo info = read_subheader(sector);
    if (!info.audio || info.eight_bit) {
        return 0;
    }
    const uint8_t* groups = sector + 8;
    // In stereo the units go left, right, left and so on, and each side's samples go to every other place in `out`
    int written[2] = {0, 0};
    for (int g = 0; g < 18; ++g) {
        const uint8_t* group = groups + g * 128;
        for (int unit = 0; unit < 8; ++unit) {
            const uint8_t parameters = group[4 + unit];
            int shift = parameters & 0x0F;
            if (shift > 12) {
                shift = 9;  // the hardware treats the unused shifts 13-15 like 9
            }
            const int filter = (parameters >> 4) & 0x03;
            const int side = info.stereo ? (unit & 1) : 0;
            int previous = state.previous[side], before_previous = state.before_previous[side];
            for (int i = 0; i < 28; ++i) {
                // Unit n's 4-bit values sit in byte n/2 of each 4-byte row, low half for even units
                const int nibble = (group[16 + i * 4 + (unit >> 1)] >> ((unit & 1) * 4)) & 0x0F;
                const int value = int16_t(uint16_t(nibble << 12)) >> shift;
                const int sample = audio::clamp16(
                    value + ((previous * audio::kWeightPrevious[filter] +
                              before_previous * audio::kWeightBeforePrevious[filter] + 32) >> 6));
                before_previous = previous;
                previous = sample;
                if (info.stereo) {
                    out[(written[side]++) * 2 + side] = int16_t(sample);
                } else {
                    out[written[0]++] = int16_t(sample);
                }
            }
            state.previous[side] = previous;
            state.before_previous[side] = before_previous;
        }
    }
    return written[0];
}

void RateConversion::put(int16_t left, int16_t right)
{
    newest_ = (newest_ + 1) & 31;
    ring_[0][newest_] = left;
    ring_[1][newest_] = right;
}

// At 37800 Hz each sample times its weight is divided by 32768, rounding down, before they're added, as psx-spx gives
// it. At 18900 Hz, where the page gives no arithmetic, the sum is.
void RateConversion::give(const int16_t* weights, int count, bool newest_first, std::vector<float>& out) const
{
    for (int side = 0; side < 2; ++side) {
        int sum = 0;
        for (int k = 0; k < count; ++k) {
            const int before_newest = newest_first ? k : count - 1 - k;
            const int weighted = ring_[side][(newest_ - before_newest) & 31] * weights[k];
            sum += rate_ == 18900 ? weighted : weighted >> 15;
        }
        if (rate_ == 18900) {
            sum >>= 15;
        }
        out.push_back(float(std::clamp(sum, -32768, 32767)));
    }
}

void RateConversion::add(int16_t left, int16_t right, std::vector<float>& out)
{
    if (rate_ == 18900) {
        // First the pairs that lie before the new one
        for (; sevenths_ < 7; sevenths_ += 3) {
            give(kFrom18900.weight[sevenths_], 25, false, out);
        }
        put(left, right);
        for (sevenths_ -= 7; sevenths_ < 7; sevenths_ += 3) {
            give(kFrom18900.weight[sevenths_], 25, false, out);
        }
        return;
    }
    put(left, right);
    if (++taken_ == 6) {
        taken_ = 0;
        for (int table = 0; table < 7; ++table) {
            give(kFrom37800.weight[table], 29, true, out);
        }
    }
}

}  // namespace xa
