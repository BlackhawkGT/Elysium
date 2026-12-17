#include "audio/voice_clips.h"

#include "audio/xa_decoder.h"

#include <algorithm>
#include <map>

namespace voice_clips {

const char* xa_file(int file_number)
{
    static const char* const files[] = {
        "XA/COM_18.XA", nullptr,        "XA/ST02_37.XA", "XA/ST1F_18.XA", "XA/ST1F_37.XA",
        "XA/ST15_37.XA", "XA/ST15_18.XA", nullptr,        nullptr,         "XA/ST1E_18.XA",
        nullptr,        "XA/ST10_18.XA", nullptr,        "XA/ST26_18.XA", "XA/ST12_37.XA",
        "XA/ST12_18.XA", nullptr,        "XA/ST2D_18.XA", "XA/ST40_37.XA", "XA/ST40_18.XA",
    };
    return file_number >= 0 && file_number < int(std::size(files)) ? files[file_number] : nullptr;
}

bool scan(const DataFolder& data, std::vector<Clip>& clips, std::string& error)
{
    clips.clear();
    constexpr uint32_t kChunk = 4096;  // sectors read at a time
    for (int file = 0; file < 20; ++file) {
        const char* path = xa_file(file);
        if (!path) {
            continue;
        }
        const DataFolder::File* data_file = data.find(path);
        if (!data_file) {
            error = std::string("The data folder has no ") + path;
            return false;
        }
        std::map<int, uint32_t> open;  // the channels with a clip going on, and where it started
        std::vector<Clip> found;
        std::vector<uint8_t> sectors;
        for (uint32_t first = 0; first < data_file->sectors; first += kChunk) {
            const uint32_t count = std::min(kChunk, data_file->sectors - first);
            if (!data.read_xa_sectors(path, first, count, sectors)) {
                error = std::string("Could not read ") + path;
                return false;
            }
            for (uint32_t s = 0; s < count; ++s) {
                const xa::SectorInfo info = xa::read_subheader(sectors.data() + size_t(s) * xa::kSectorSize);
                if (!info.audio) {
                    continue;
                }
                const auto it = open.try_emplace(info.channel, first + s).first;
                if (info.end_of_clip) {
                    found.push_back({uint8_t(file), info.channel, it->second, first + s});
                    open.erase(it);
                }
            }
        }
        std::sort(found.begin(), found.end(), [](const Clip& a, const Clip& b) {
            return a.channel != b.channel ? a.channel < b.channel : a.first_sector < b.first_sector;
        });
        clips.insert(clips.end(), found.begin(), found.end());
    }
    return true;
}

const Clip* find(Region region, int file_number, int clip_index)
{
    const Clip* table = region == Region::Japan ? kJapaneseVoiceClips : kUsVoiceClips;
    const size_t count = region == Region::Japan ? kJapaneseVoiceClipCount : kUsVoiceClipCount;
    int index = 0;
    for (size_t i = 0; i < count; ++i) {
        if (table[i].file == file_number && index++ == clip_index) {
            return &table[i];
        }
    }
    return nullptr;
}

int index_of(Region region, int file_number, int channel, uint32_t first_sector, uint32_t last_sector)
{
    const Clip* table = region == Region::Japan ? kJapaneseVoiceClips : kUsVoiceClips;
    const size_t count = region == Region::Japan ? kJapaneseVoiceClipCount : kUsVoiceClipCount;
    int index = 0;
    for (size_t i = 0; i < count; ++i) {
        if (table[i].file != file_number) {
            continue;
        }
        if (table[i].channel == channel && table[i].first_sector >= first_sector &&
            table[i].first_sector <= last_sector) {
            return index;
        }
        ++index;
    }
    return -1;
}

}  // namespace voice_clips
