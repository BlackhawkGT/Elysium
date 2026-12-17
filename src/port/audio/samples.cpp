#include "audio/samples.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstring>

namespace audio {
namespace {

// A loop whose passes never settle is cut after this many, which no sample of the game reaches
constexpr int kMostPasses = 64;

}  // namespace

void decode_block(const uint8_t* block, AdpcmHistory& history, int16_t* out)
{
    int shift = block[0] & 0x0F;
    if (shift > 12) {
        shift = 9;  // the chip treats the unused shifts 13-15 like 9
    }
    const int filter = std::min((block[0] >> 4) & 0x07, 4);
    for (int i = 0; i < kSamplesPerBlock; ++i) {
        const int nibble = (block[2 + i / 2] >> ((i & 1) * 4)) & 0x0F;
        const int value = int16_t(uint16_t(nibble << 12)) >> shift;
        const int sample = clamp16(value + ((history.previous * kWeightPrevious[filter] +
                                             history.before_previous * kWeightBeforePrevious[filter] + 32) >> 6));
        history.before_previous = history.previous;
        history.previous = sample;
        out[i] = int16_t(sample);
    }
}

std::vector<int16_t> decode_adpcm(const uint8_t* blocks, size_t bytes)
{
    std::vector<int16_t> out(samples_in(bytes));
    AdpcmHistory history;
    for (size_t b = 0; b < bytes / kBlockSize; ++b) {
        decode_block(blocks + b * kBlockSize, history, out.data() + b * kSamplesPerBlock);
    }
    return out;
}

std::vector<std::shared_ptr<const Sample>> SampleStore::store(uint32_t place, const void* bytes, size_t size)
{
    const uint32_t end = place + uint32_t(size);
    // What lay under it goes, with what was decoded from there
    std::erase_if(banks_, [&](const Bank& bank) {
        return bank.place >= place && bank.place + bank.bytes.size() <= end;
    });
    std::vector<std::shared_ptr<const Sample>> dropped;
    for (auto it = decoded_.begin(); it != decoded_.end();) {
        if (it->first < end && it->second.end > place) {
            dropped.push_back(std::move(it->second.sample));
            it = decoded_.erase(it);
        } else {
            ++it;
        }
    }
    const auto* first = static_cast<const uint8_t*>(bytes);
    banks_.push_back({place, std::vector<uint8_t>(first, first + size)});
    return dropped;
}

std::shared_ptr<const Sample> SampleStore::at(uint32_t place)
{
    place &= kMemorySize - kBlockSize;
    if (const auto found = decoded_.find(place); found != decoded_.end()) {
        return found->second.sample;
    }
    auto made = std::make_shared<Sample>();
    Sample& sample = *made;
    sample.samples.assign(3, 0);
    uint32_t end = place;
    const auto bank = std::find_if(banks_.rbegin(), banks_.rend(), [&](const Bank& b) {
        return place >= b.place && place - b.place + kBlockSize <= b.bytes.size();
    });
    if (bank != banks_.rend()) {
        // The blocks as a voice walks them, on from the start and, at an end mark that repeats, back to the last
        // block marked as the loop's start. A key-on points the loop at the start, as the chip's does
        // (https://problemkaputt.de/psxspx-spu-voice-flags.htm).
        const uint8_t* blocks = bank->bytes.data();
        const uint32_t count = uint32_t(bank->bytes.size() / kBlockSize);
        const uint32_t first = (place - bank->place) / kBlockSize;
        uint32_t block = first, loop = first, farthest = first;
        uint32_t last_end = 0, last_loop = 0;  // where the last pass ended, and the loop it went back to
        AdpcmHistory history;
        int16_t decoded[kSamplesPerBlock];
        for (int passes = 0;;) {
            const uint8_t* at = blocks + size_t(block) * kBlockSize;
            farthest = std::max(farthest, block);
            decode_block(at, history, decoded);
            sample.samples.insert(sample.samples.end(), decoded, decoded + kSamplesPerBlock);
            if (at[1] & kLoopStart) {
                loop = block;
            }
            if (!(at[1] & kLoopEnd)) {
                if (++block == count) {
                    break;
                }
                continue;
            }
            const uint32_t now = uint32_t(sample.samples.size() - 3);
            if (passes == 0) {
                sample.first_end = now;
            }
            if (!(at[1] & kLoopRepeat)) {
                break;
            }
            sample.repeats = true;
            // A pass that ends as the last one did, going back to the same place, repeats that one from here on
            if (passes > 0 && loop == last_loop &&
                std::equal(sample.samples.end() - 3, sample.samples.end(), sample.samples.begin() + last_end)) {
                sample.repeat_from = last_end;
                break;
            }
            if (++passes == kMostPasses) {
                SDL_Log("The sample at 0x%X repeats with passes that never settle", place);
                sample.repeat_from = last_end;
                break;
            }
            last_end = now;
            last_loop = loop;
            block = loop;
        }
        end = bank->place + (farthest + 1) * kBlockSize;
    }
    sample.length = uint32_t(sample.samples.size() - 3);
    decoded_[place] = {made, end};
    return made;
}

}  // namespace audio
