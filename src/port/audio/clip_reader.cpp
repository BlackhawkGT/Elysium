#include "audio/clip_reader.h"

#include <SDL3/SDL.h>

#include <algorithm>

namespace xa {
namespace {

// Enough silence after a clip for its last pair to come out of the filter, in whole steps of 6 pairs
constexpr int kSilenceAfterClip = 30;

}  // namespace

ClipReader::ClipReader(const std::filesystem::path& file, const voice_clips::Clip& clip)
    : clip_(clip), file_(file, std::ios::binary), next_(clip.first_sector)
{
    if (!file_) {
        SDL_Log("The voice file %s can't be opened", file.string().c_str());
        broken_ = true;
    }
}

void ClipReader::add(int16_t left, int16_t right, std::vector<float>& out)
{
    if (!conversion_) {
        conversion_.emplace(sample_rate_);
    }
    conversion_->add(left, right, out);
    ++pairs_;
}

void ClipReader::add_silence(uint64_t pairs, std::vector<float>& out)
{
    for (uint64_t i = 0; i < pairs; ++i) {
        add(0, 0, out);
    }
}

void ClipReader::read(uint32_t sectors, std::vector<float>& out)
{
    if (all_read()) {
        return;
    }
    const uint32_t count = std::min(sectors, clip_.last_sector + 1 - next_);
    if (!broken_) {
        sectors_.resize(size_t(count) * kSectorSize);
        file_.clear();
        file_.seekg(std::streamoff(next_) * kSectorSize);
        broken_ = !file_.read(reinterpret_cast<char*>(sectors_.data()), std::streamsize(sectors_.size()));
        if (broken_) {
            SDL_Log("The voice file can't be read at sector %u", next_);
        }
    }
    int16_t decoded[kSamplesPerSector];
    for (uint32_t s = 0; !broken_ && s < count; ++s) {
        const uint8_t* sector = sectors_.data() + size_t(s) * kSectorSize;
        const SectorInfo info = read_subheader(sector);
        if (!info.audio || info.channel != clip_.channel) {
            continue;
        }
        const int frames = decode_sector(sector, state_, decoded);
        sample_rate_ = info.sample_rate;
        if (!heard_) {
            heard_ = true;
            add_silence(uint64_t(next_ + s - clip_.first_sector) * uint64_t(sample_rate_) / kSectorsPerSecond, out);
        }
        for (int i = 0; i < frames; ++i) {
            if (info.stereo) {
                add(decoded[2 * i], decoded[2 * i + 1], out);
            } else {
                add(decoded[i], decoded[i], out);
            }
        }
    }
    next_ = broken_ ? clip_.last_sector + 1 : next_ + count;
    if (all_read()) {
        const uint64_t length =
            uint64_t(clip_.last_sector + 1 - clip_.first_sector) * uint64_t(sample_rate_) / kSectorsPerSecond;
        if (!broken_ && pairs_ + kSilenceAfterClip < length) {
            add_silence(length - pairs_ - kSilenceAfterClip, out);
        }
        if (pairs_ > 0) {
            add_silence(kSilenceAfterClip, out);
        }
    }
}

}  // namespace xa
