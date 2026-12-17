#include "platform/disc_container.h"

#include "platform/ps1_numbers.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace disc_container {
namespace {

std::string hex(uint32_t value)
{
    char text[16];
    std::snprintf(text, sizeof(text), "0x%x", value);
    return text;
}

constexpr size_t kPaletteRectAt = 0x0C, kImageRectAt = 0x14, kPaletteGoesAt = 0x26;

}  // namespace

ImageHeader read_image_header(const std::array<uint8_t, kHeaderSize>& header)
{
    auto rect = [&](size_t at) {
        return ImageRect{read_u16(&header[at]), read_u16(&header[at + 2]), read_u16(&header[at + 4]),
                         read_u16(&header[at + 6])};
    };
    return {rect(kPaletteRectAt), rect(kImageRectAt), header[kPaletteGoesAt]};
}

bool is_compressed_type(uint32_t type)
{
    return type == kCompressed4 || type == kCompressed12 || type == kCompressed13 || type == kCompressed19 ||
           type == kCompressed20 || type == kCompressedMusic9 || type == kCompressedMusic;
}

bool is_music_type(uint32_t type)
{
    return type == kStoredMusic8 || type == kCompressedMusic9 || type == kStoredMusic15 || type == kCompressedMusic;
}

bool decompress(std::span<const uint8_t> file, size_t bit_table_offset, size_t bit_table_bytes, size_t data_offset,
                uint32_t size, std::vector<uint8_t>& out, size_t& end, std::string& error)
{
    out.clear();
    out.reserve(size);
    if (bit_table_bytes < 4 || bit_table_offset + bit_table_bytes > file.size()) {
        error = "the compressed data's bit table lies outside the file";
        return false;
    }
    uint32_t blocks_left = (size >> 13) + ((size & 0x1FFF) ? 1 : 0);
    size_t block_start = 0;
    size_t pos = data_offset;
    size_t next_word = bit_table_offset + 4;
    uint32_t word = read_u32(file.data() + bit_table_offset);
    uint32_t bit = 0x80000000u;
    for (;;) {
        if (pos + 2 > file.size()) {
            error = "the compressed data runs past the end of the file";
            return false;
        }
        const uint16_t unit = read_u16(file.data() + pos);
        pos += 2;
        if (!(word & bit)) {
            out.push_back(uint8_t(unit));
            out.push_back(uint8_t(unit >> 8));
        } else if (unit == 0xFFFF) {
            // At the end of an 8 KB block, copies count from the next block on
            block_start += 0x2000;
            if (--blocks_left == 0) {
                end = pos;
                return true;
            }
        } else {
            size_t from = block_start + (unit >> 3);
            const int count = (unit & 7) + 2;
            for (int i = 0; i < count; ++i, from += 2) {
                if (from + 1 >= out.size()) {
                    error = "the compressed data copies from beyond what has been unpacked";
                    return false;
                }
                // One unit at a time, since a copy may repeat units it has just written
                const uint8_t low = out[from], high = out[from + 1];
                out.push_back(low);
                out.push_back(high);
            }
        }
        bit >>= 1;
        if (bit == 0) {
            if (next_word + 4 > bit_table_offset + bit_table_bytes) {
                error = "the compressed data's bit table ran out";
                return false;
            }
            word = read_u32(file.data() + next_word);
            next_word += 4;
            bit = 0x80000000u;
        }
    }
}

bool read_chunks(std::span<const uint8_t> file, std::vector<Chunk>& chunks, std::string& error)
{
    chunks.clear();
    size_t offset = 0;
    while (offset + 16 <= file.size()) {
        const uint32_t type = read_u32(file.data() + offset);
        if (type == 0 || type > kLastType) {
            offset += kSectorSize;  // not the start of a chunk, so it looks at the next sector
            continue;
        }
        Chunk chunk;
        chunk.offset = uint32_t(offset);
        chunk.type = type;
        chunk.size = read_u32(file.data() + offset + 4);
        chunk.sectors = read_u32(file.data() + offset + 8);
        chunk.destination = read_u32(file.data() + offset + 12);
        std::memcpy(chunk.header.data(), file.data() + offset,
                    std::min<size_t>(kHeaderSize, file.size() - offset));
        const std::string where = " (chunk at " + hex(uint32_t(offset)) + ", type " + std::to_string(type) + ")";

        if (is_compressed_type(type) || type == kCompressedImage) {
            if (offset + kHeaderSize > file.size()) {
                error = "a chunk header is cut off" + where;
                return false;
            }
            // Compressed images keep the bit table's length further down, as their header starts with the rectangles
            const size_t table_bytes = read_u16(file.data() + offset + (type == kCompressedImage ? 0x24 : 0x10));
            size_t end = 0;
            if (!decompress(file, offset + kHeaderSize, table_bytes, offset + kHeaderSize + table_bytes, chunk.size,
                            chunk.data, end, error)) {
                error += where;
                return false;
            }
            chunk.stored_bytes = uint32_t(end - offset);
        } else if (type == kProgramCode || type == kStoredData10 || type == kStoredData11 || type == kMessageText ||
                   type == kStoredMusic8 || type == kStoredMusic15 || type == kStaffRollStream) {
            if (offset + kHeaderSize + chunk.size > file.size()) {
                error = "a chunk runs past the end of the file" + where;
                return false;
            }
            chunk.data.assign(file.begin() + std::ptrdiff_t(offset + kHeaderSize),
                              file.begin() + std::ptrdiff_t(offset + kHeaderSize + chunk.size));
            chunk.stored_bytes = kHeaderSize + chunk.size;
        } else if (type == kSoundBank5 || type == kSoundBank14) {
            const uint32_t table_bytes = read_u32(file.data() + offset + kBankTableBytesAt);
            const uint32_t sample_bytes = read_u32(file.data() + offset + kBankSampleBytesAt);
            const size_t samples = offset + (kHeaderSize + table_bytes + kSectorSize - 1) / kSectorSize * kSectorSize;
            if (samples + sample_bytes > file.size()) {
                error = "a sound bank runs past the end of the file" + where;
                return false;
            }
            chunk.data.assign(file.begin() + std::ptrdiff_t(offset + kHeaderSize),
                              file.begin() + std::ptrdiff_t(offset + kHeaderSize + table_bytes));
            chunk.data.insert(chunk.data.end(), file.begin() + std::ptrdiff_t(samples),
                              file.begin() + std::ptrdiff_t(samples + sample_bytes));
            chunk.stored_bytes = uint32_t(samples - offset + sample_bytes);
        } else if (type == kImage) {
            // The palette follows the header; the image starts with the next sector
            const ImageHeader rects = read_image_header(chunk.header);
            const size_t palette_bytes = size_t(rects.palette.width) * rects.palette.height * 2;
            const size_t image_bytes = size_t(rects.image.width) * rects.image.height * 2;
            if (offset + kHeaderSize + palette_bytes > file.size() ||
                (image_bytes && offset + kSectorSize + image_bytes > file.size())) {
                error = "an image runs past the end of the file" + where;
                return false;
            }
            chunk.data.assign(file.begin() + std::ptrdiff_t(offset + kHeaderSize),
                              file.begin() + std::ptrdiff_t(offset + kHeaderSize + palette_bytes));
            chunk.stored_bytes = kSectorSize;
            if (image_bytes) {
                chunk.data.insert(chunk.data.end(), file.begin() + std::ptrdiff_t(offset + kSectorSize),
                                  file.begin() + std::ptrdiff_t(offset + kSectorSize + image_bytes));
                chunk.stored_bytes += uint32_t(image_bytes);
            }
        } else {
            // A type whose layout isn't known is skipped by its length
            chunk.stored_bytes = chunk.sectors * kSectorSize;
            chunks.push_back(std::move(chunk));
            offset += size_t(std::max<uint32_t>(chunks.back().sectors, 1)) * kSectorSize;
            continue;
        }
        chunk.readable = true;
        if ((chunk.stored_bytes + kSectorSize - 1) / kSectorSize != chunk.sectors) {
            error = "the chunk's length in sectors doesn't match its contents" + where;
            return false;
        }
        offset += size_t(chunk.sectors) * kSectorSize;
        chunks.push_back(std::move(chunk));
    }
    return true;
}

}  // namespace disc_container
