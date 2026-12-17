#pragma once
// Reads the game's container files (DAT/ST*.BIN, COMMON/*.BIN), chunks on 2048-byte sectors each with a 48-byte
// header, most of them compressed. From the PS1 loader and decompressor (SLPS_027.11, chunk types at 0x8006935C,
// decompressor at 0x8001D378).
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace disc_container {

constexpr uint32_t kSectorSize = 0x800;
constexpr uint32_t kHeaderSize = 0x30;

// Chunk types whose layout is known. Types that are not listed are skipped by their length in sectors.
enum ChunkType : uint32_t {
    kProgramCode = 1,        // a piece of the game's code (the game's C replaces it, so it never runs)
    kImage = 2,            // a palette and an image for video memory, stored as is
    kCompressedImage = 3,  // a palette and an image, compressed
    kCompressed4 = 4,
    kSoundBank5 = 5,         // a sound bank, the instrument table and then the samples (from the next sector on)
    kStoredMusic8 = 8,       // tunes, stored as is (one after the other, each starting with its size)
    kCompressedMusic9 = 9,   // tunes, compressed like type 16; on the discs only the title screen's tune
    kStoredData10 = 10,
    kStoredData11 = 11,
    kCompressed12 = 12,
    kCompressed13 = 13,
    kSoundBank14 = 14,       // a stage's sound bank, laid out like type 5
    kStoredMusic15 = 15,     // tunes, stored as is
    kCompressedMusic = 16,   // tunes, compressed
    kMessageText = 18,       // message scripts, stored as is
    kCompressed19 = 19,
    kCompressed20 = 20,
    kStaffRollStream = 21,   // the staff roll's music (COMMON/STAFF.BIN), a part of one channel's samples stored as
                             // is, or a marker between parts
    kLastType = 21,
};

bool is_compressed_type(uint32_t type);
// Whether a chunk holds tunes; the sound bank with their instruments comes after it in the same file
bool is_music_type(uint32_t type);

struct Chunk {
    uint32_t offset = 0;       // where the chunk starts in the file
    uint32_t type = 0;
    uint32_t size = 0;         // from the header, the unpacked size for compressed chunks
    uint32_t sectors = 0;      // the chunk's length in the file, in sectors (header sector included)
    uint32_t destination = 0;  // from the header, where the PS1 loader puts the contents
    std::array<uint8_t, kHeaderSize> header{};
    bool readable = false;     // false for types whose layout isn't known; their data is left empty
    uint32_t stored_bytes = 0; // how many bytes of the file the chunk takes, header included
    std::vector<uint8_t> data; // the contents, unpacked. An image is the palette, then the image, and a sound bank
                               // the instrument table, then the samples.
};

// The rectangles of an image chunk's palette and image in video memory, from its header
struct ImageRect {
    uint16_t x, y, width, height;
};
struct ImageHeader {
    ImageRect palette, image;
    uint8_t palette_goes;  // 0 for video memory itself, 1 and 2 for the palettes the game changes
};
ImageHeader read_image_header(const std::array<uint8_t, kHeaderSize>& header);

// Where a sound bank chunk's header keeps the bytes of its instrument table and of its samples
constexpr size_t kBankTableBytesAt = 0x14, kBankSampleBytesAt = 0x18;
// Where the header of a type 10 to 13 chunk keeps the number of the buffer it goes to
constexpr size_t kStoredBufferAt = 0x10, kCompressedBufferAt = 0x14;

// Unpacks one compressed stream. The stream is a table of 32-bit words, read one bit at a time from the top bit,
// followed by 16-bit units. For each bit, 0 copies the next unit as it is, and 1 reads a unit T that either ends an
// 8 KB block of output (T = 0xFFFF) or copies (T & 7) + 2 units from earlier in the current block, starting
// (T >> 3) bytes into it. It stops after the last block of `size` bytes. `end` receives where the stream ended.
bool decompress(std::span<const uint8_t> file, size_t bit_table_offset, size_t bit_table_bytes, size_t data_offset,
                uint32_t size, std::vector<uint8_t>& out, size_t& end, std::string& error);

bool read_chunks(std::span<const uint8_t> file, std::vector<Chunk>& chunks, std::string& error);

}  // namespace disc_container
