#pragma once
// Reads the player's PS1 disc image, a .cue sheet, a .bin or .img with 2352- or 2336-byte sectors, or an .iso with
// 2048. Only the first track is read, since PS1 discs keep all their files there.
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

namespace disc {

constexpr int kUserDataSize = 2048;     // the file data in an ordinary sector
constexpr int kMode2SectorSize = 2336;  // a whole sector after its header, an 8-byte subheader and 2328 bytes
constexpr int kSubheaderSize = 8;

// What the subheader's third byte says about a sector
constexpr int kSubmodeByte = 2;
constexpr uint8_t kSubmodeAudio = 0x04;
constexpr uint8_t kSubmodeData = 0x08;
constexpr uint8_t kSubmodeForm2 = 0x20;
constexpr uint8_t kSubmodeRealTime = 0x40;

// What the disc's folder listing says about a file (the XA part of its description)
constexpr uint16_t kXaForm1 = 0x0800;        // ordinary file
constexpr uint16_t kXaForm2 = 0x1000;        // streamed audio sectors
constexpr uint16_t kXaInterleaved = 0x2000;  // several streams woven together
constexpr uint16_t kXaCdAudio = 0x4000;      // points at a CD audio track, not at data
constexpr uint16_t kXaFolder = 0x8000;

class Image {
public:
    Image() = default;
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    ~Image();

    bool open(const std::filesystem::path& path, std::string& error);
    // Bytes per sector in the image file, 2352 (whole sectors), 2336 (without the header) or 2048 (data only)
    int sector_size() const { return sector_size_; }
    // False for 2048-byte images, which have dropped the subheaders and with them the XA audio
    bool has_subheaders() const { return sector_size_ != kUserDataSize; }
    uint32_t sector_count() const { return sector_count_; }
    // The file that holds the track, which is the .bin a .cue sheet names, or the image itself

    // The 2048 bytes of file data in a sector
    bool read_user_data(uint32_t sector, uint8_t* out);
    // A whole sector after its header, the 8-byte subheader and then 2328 bytes (needs has_subheaders())
    bool read_mode2(uint32_t sector, uint8_t* out);

private:
    bool read_raw(uint32_t sector);
    bool find_sector_size(std::string& error);

    std::FILE* file_ = nullptr;
    std::filesystem::path track_file_;
    int sector_size_ = 0;
    uint64_t track_offset_ = 0;  // where the first track starts in the file (from the cue sheet)
    uint32_t sector_count_ = 0;
    std::vector<uint8_t> raw_;
};

struct DiscFile {
    std::string path;            // as on the disc, upper case, '/' between folders, no ";1", such as "COMMON/GAME.BIN"
    uint32_t first_sector = 0;   // where the file starts on the disc
    uint32_t size = 0;           // size in the folder listing, 2048 bytes per sector, also for XA audio files
    uint16_t xa_attributes = 0;  // the kXa values above, 0 when the listing has no XA part
    uint32_t sectors() const { return (size + kUserDataSize - 1) / kUserDataSize; }
};

// Lists every file on the disc (folders themselves are not listed), in disc order
bool list_files(Image& image, std::vector<DiscFile>& files, std::string& error);

}  // namespace disc
