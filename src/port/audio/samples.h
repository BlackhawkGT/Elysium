#pragma once
// The game's samples, decoded once from the PS1's 4-bit blocks and found by their place in sound memory
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <vector>

namespace audio {

constexpr uint32_t kMemorySize = 512 * 1024;  // the places the game names lie below this
constexpr int kBlockSize = 16;
constexpr int kSamplesPerBlock = 28;

constexpr uint32_t samples_in(size_t bytes)
{
    return uint32_t(bytes / kBlockSize * kSamplesPerBlock);
}

// Prediction weights of the 5 filters, in 64ths, as in new = value + previous * a + before_previous * b. The CD
// drive's voice clips use the first 4.
inline constexpr int kWeightPrevious[5] = {0, 60, 115, 98, 122};
inline constexpr int kWeightBeforePrevious[5] = {0, 0, -52, -55, -60};

constexpr int clamp16(int v)
{
    return v < -32768 ? -32768 : v > 32767 ? 32767 : v;
}

// Loop markers in a block's second byte
constexpr uint8_t kLoopEnd = 0x01;     // after this block, jump to the loop start
constexpr uint8_t kLoopRepeat = 0x02;  // with kLoopEnd, keep playing from the loop start (without it, stop)
constexpr uint8_t kLoopStart = 0x04;   // this block is where the loop starts

// The two samples before the current one, carried from block to block
struct AdpcmHistory {
    int previous = 0;
    int before_previous = 0;
};
void decode_block(const uint8_t* block, AdpcmHistory& history, int16_t* out);
// Turns all blocks of a sample into 16-bit sound (28 samples per block)
std::vector<int16_t> decode_adpcm(const uint8_t* blocks, size_t bytes);

// A sample as a voice plays it. Each pass of a loop decodes on from the last, so a sample that repeats holds its passes
// until one ends as the one before it did, and goes back to the start of that one.
struct Sample {
    // After 3 silent samples, which a voice reads before the first one
    std::vector<int16_t> samples;
    uint32_t length = 0;       // without those 3
    uint32_t first_end = 0;    // where it first reaches its end mark, 0 when it has none
    uint32_t repeat_from = 0;  // where one that repeats goes on after its length
    bool repeats = false;
};

// On the game's thread
class SampleStore {
public:
    // Returns what was decoded from what lay there before, for the caller to keep while a voice may still play it
    std::vector<std::shared_ptr<const Sample>> store(uint32_t place, const void* bytes, size_t size);
    // Decoded the first time it is asked for. The place is taken as the chip takes it, within its 512 KB at a block's
    // start, and a sample with no end mark runs to its bank's end.
    std::shared_ptr<const Sample> at(uint32_t place);

private:
    struct Bank {
        uint32_t place = 0;
        std::vector<uint8_t> bytes;
    };
    struct Decoded {
        std::shared_ptr<const Sample> sample;
        uint32_t end = 0;  // the place after its last block
    };
    std::vector<Bank> banks_;  // the newest last
    std::map<uint32_t, Decoded> decoded_;
};

}  // namespace audio
