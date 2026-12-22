#include "platform/memory_card_image.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <numeric>
#include <string>
#include <string_view>
#include <system_error>

namespace memory_card_image {
namespace {

using namespace std::string_view_literals;

// A card's layout, from https://psx-spx.consoledev.net/controllersandmemorycards/#memory-card-data-format
constexpr size_t kBlockSize = 8192, kBlocks = 16, kCardSize = kBlocks * kBlockSize;
// Each save's name is in a frame of the first block
constexpr size_t kFrameSize = 128, kFirstBadSector = 16, kBadSectorsEnd = 36, kLastFrame = 63;
constexpr char kSaveStart = 0x51;
constexpr size_t kNameAt = 10;

// The save slot's digit comes after these
constexpr std::string_view kUsName = "BASLUS-01140-DASH2", kJapaneseName = "BISLPS-02711-DASH2";

}  // namespace

Saves read(const std::filesystem::path& path)
{
    Saves saves;
    std::error_code error;
    const uintmax_t size = std::filesystem::file_size(path, error);
    if (error || (size != kCardSize && size != kFrameSize + kBlockSize)) {
        return saves;
    }
    std::vector<char> card(static_cast<size_t>(size));
    if (!std::ifstream(path, std::ios::binary).read(card.data(), std::streamsize(card.size()))) {
        return saves;
    }
    const auto add = [&](size_t frame, size_t block) {
        const std::string_view name(&card[frame + kNameAt], kUsName.size());
        const char* const after = name.data() + name.size();
        if (card[frame] == kSaveStart && (name == kUsName || name == kJapaneseName) && after[0] >= '0' &&
            after[0] <= '9' && after[1] == '\0') {
            saves.emplace(after[0] - '0', std::vector<char>(&card[block], &card[block] + kSaveSize));
        }
    };
    if (size != kCardSize) {
        add(0, kFrameSize);
    } else if (card[0] == 'M' && card[1] == 'C') {
        for (size_t block = 1; block < kBlocks; ++block) {
            add(block * kFrameSize, block * kBlockSize);
        }
    }
    return saves;
}

std::vector<char> make(const std::vector<std::vector<char>>& saves, bool japanese)
{
    std::vector<char> card(kCardSize);
    const auto put_frame = [&](size_t frame, std::string_view bytes) {
        const auto start = card.begin() + std::ptrdiff_t(frame * kFrameSize), last = start + kFrameSize - 1;
        std::copy(bytes.begin(), bytes.end(), start);
        *last = std::accumulate(start, last, char(0), std::bit_xor<char>());
    };
    put_frame(0, "MC");
    put_frame(kLastFrame, "MC");
    for (size_t frame = kFirstBadSector; frame < kBadSectorsEnd; ++frame) {
        put_frame(frame, "\xFF\xFF\xFF\xFF\0\0\0\0\xFF\xFF"sv);  // no bad sector
    }
    for (size_t block = 1; block < kBlocks; ++block) {
        const size_t slot = block - 1;
        if (slot >= saves.size()) {
            put_frame(block, "\xA0\0\0\0\0\0\0\0\xFF\xFF"sv);  // a free block
            continue;
        }
        // One block of 8192 bytes, with none after it
        std::string frame(1, kSaveStart);
        frame += "\0\0\0\0\x20\0\0\xFF\xFF"sv;
        frame += japanese ? kJapaneseName : kUsName;
        frame += char('0' + slot);
        put_frame(block, frame);
        std::copy(saves[slot].begin(), saves[slot].end(), card.begin() + std::ptrdiff_t(block * kBlockSize));
    }
    return card;
}

}  // namespace memory_card_image
