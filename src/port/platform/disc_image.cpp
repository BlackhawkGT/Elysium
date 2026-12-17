#include "platform/disc_image.h"

#include "platform/ps1_numbers.h"
#include "platform/utf8_path.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <sstream>

namespace disc {
namespace {

constexpr int kRawSectorSize = 2352;
constexpr uint8_t kSync[12] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00};
// A raw sector starts with the sync pattern and a 4-byte header, whose last byte is the sector's mode
constexpr int kRawHeaderSize = 16;
constexpr int kVolumeSector = 16;  // where an ISO9660 disc describes its file system
constexpr char kVolumeId[6] = {1, 'C', 'D', '0', '0', '1'};
constexpr size_t kRootFolder = 156;  // where the volume's description holds the root folder's
constexpr int kDeepestFolder = 16;   // so a listing that leads back into itself ends

// Where things lie in a folder listing's description of a file
constexpr size_t kFileSector = 2;
constexpr size_t kFileSize = 10;
constexpr size_t kFileFlags = 25;
constexpr uint8_t kIsFolder = 0x02;
constexpr size_t kNameLength = 32;
constexpr size_t kName = 33;
constexpr size_t kXaAttributes = 4;
constexpr size_t kXaSignature = 6;
constexpr size_t kXaRead = 8;  // the XA part through its signature

bool seek(std::FILE* f, uint64_t offset)
{
#ifdef _WIN32
    return _fseeki64(f, static_cast<long long>(offset), SEEK_SET) == 0;
#else
    return fseeko(f, static_cast<off_t>(offset), SEEK_SET) == 0;
#endif
}

uint64_t file_size(std::FILE* f)
{
#ifdef _WIN32
    _fseeki64(f, 0, SEEK_END);
    return static_cast<uint64_t>(_ftelli64(f));
#else
    fseeko(f, 0, SEEK_END);
    return static_cast<uint64_t>(ftello(f));
#endif
}

std::string upper(std::string s)
{
    for (char& c : s) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return s;
}

// The first track of a .cue sheet
struct CueTrack {
    std::filesystem::path file;
    int sector_size = 0;
    uint64_t offset = 0;
};

bool parse_cue(const std::filesystem::path& cue, CueTrack& track, std::string& error)
{
    std::ifstream in(cue);
    if (!in) {
        error = "Could not open the cue sheet " + cue.string();
        return false;
    }
    std::string line, current_file;
    bool in_track1 = false;
    while (std::getline(in, line)) {
        std::istringstream words(line);
        std::string keyword;
        words >> keyword;
        keyword = upper(keyword);
        if (keyword == "FILE") {
            // FILE "name with spaces.bin" BINARY
            size_t first = line.find('"'), last = line.rfind('"');
            if (first != std::string::npos && last > first) {
                current_file = line.substr(first + 1, last - first - 1);
            } else {
                words >> current_file;
            }
            in_track1 = false;
        } else if (keyword == "TRACK") {
            int number = 0;
            std::string mode;
            words >> number >> mode;
            mode = upper(mode);
            in_track1 = number == 1;
            if (in_track1) {
                track.file = cue.parent_path() / utf8_path(current_file);
                if (mode == "MODE2/2352" || mode == "MODE1/2352") {
                    track.sector_size = kRawSectorSize;
                } else if (mode == "MODE2/2336") {
                    track.sector_size = kMode2SectorSize;
                } else if (mode == "MODE1/2048" || mode == "MODE2/2048") {
                    track.sector_size = kUserDataSize;
                } else {
                    error = "Track 1 of the cue sheet is " + mode + ", not a data track";
                    return false;
                }
            }
        } else if (keyword == "INDEX" && in_track1) {
            int number = 0;
            std::string msf;
            words >> number >> msf;
            if (number == 1) {
                int m = 0, s = 0, f = 0;
                if (std::sscanf(msf.c_str(), "%d:%d:%d", &m, &s, &f) == 3) {
                    track.offset = uint64_t((m * 60 + s) * 75 + f) * uint64_t(track.sector_size);
                }
                return true;
            }
        }
    }
    if (track.sector_size == 0) {
        error = "The cue sheet has no track 1";
        return false;
    }
    return true;
}

}  // namespace

Image::~Image()
{
    if (file_) {
        std::fclose(file_);
    }
}

bool Image::open(const std::filesystem::path& path, std::string& error)
{
    track_file_ = path;
    track_offset_ = 0;
    sector_size_ = 0;
    if (upper(path.extension().string()) == ".CUE") {
        CueTrack track;
        if (!parse_cue(path, track, error)) {
            return false;
        }
        track_file_ = track.file;
        track_offset_ = track.offset;
        sector_size_ = track.sector_size;
    }
#ifdef _WIN32
    file_ = _wfopen(track_file_.c_str(), L"rb");
#else
    file_ = std::fopen(track_file_.c_str(), "rb");
#endif
    if (!file_) {
        error = "Could not open " + track_file_.string();
        return false;
    }
    return find_sector_size(error);
}

bool Image::find_sector_size(std::string& error)
{
    const uint64_t size = file_size(file_);
    // Every ISO9660 disc has "\1CD001" in sector 16, and where those bytes land in the file tells the sector size. Raw
    // sectors put the data 24 bytes in (16 for Mode 1), and 2336-byte sectors 8 bytes in.
    auto has_file_system_at = [&](int sector_size, int data_offset) {
        uint8_t id[sizeof(kVolumeId)] = {};
        uint64_t at = track_offset_ + kVolumeSector * uint64_t(sector_size) + uint64_t(data_offset);
        return at + sizeof(id) <= size && seek(file_, at) && std::fread(id, 1, sizeof(id), file_) == sizeof(id) &&
               std::memcmp(id, kVolumeId, sizeof(id)) == 0;
    };
    if (sector_size_ == 0) {
        // Without a cue sheet, raw images start with the sync pattern and the others are told apart by the file system
        uint8_t sync[sizeof(kSync)] = {};
        if (seek(file_, track_offset_) && std::fread(sync, 1, sizeof(sync), file_) == sizeof(sync) &&
            std::memcmp(sync, kSync, sizeof(sync)) == 0) {
            sector_size_ = kRawSectorSize;
        } else if (has_file_system_at(kMode2SectorSize, kSubheaderSize)) {
            sector_size_ = kMode2SectorSize;
        } else if (has_file_system_at(kUserDataSize, 0)) {
            sector_size_ = kUserDataSize;
        }
    }
    bool found = sector_size_ == kRawSectorSize
                     ? (has_file_system_at(kRawSectorSize, kRawHeaderSize + kSubheaderSize) ||
                        has_file_system_at(kRawSectorSize, kRawHeaderSize))
                 : sector_size_ == kMode2SectorSize ? has_file_system_at(kMode2SectorSize, kSubheaderSize)
                 : sector_size_ == kUserDataSize    ? has_file_system_at(kUserDataSize, 0)
                                                    : false;
    if (!found) {
        error = "This file holds no CD file system, so it is not a disc image this program can read.";
        return false;
    }
    sector_count_ = static_cast<uint32_t>((size - track_offset_) / uint64_t(sector_size_));
    raw_.resize(size_t(sector_size_));
    return true;
}

bool Image::read_raw(uint32_t sector)
{
    if (sector >= sector_count_) {
        return false;
    }
    return seek(file_, track_offset_ + uint64_t(sector) * uint64_t(sector_size_)) &&
           std::fread(raw_.data(), 1, raw_.size(), file_) == raw_.size();
}

bool Image::read_user_data(uint32_t sector, uint8_t* out)
{
    if (!read_raw(sector)) {
        return false;
    }
    size_t offset = 0;
    if (sector_size_ == kRawSectorSize) {
        // Mode 1 sectors have no subheader
        offset = raw_[kRawHeaderSize - 1] == 1 ? kRawHeaderSize : kRawHeaderSize + kSubheaderSize;
    } else if (sector_size_ == kMode2SectorSize) {
        offset = kSubheaderSize;
    }
    std::memcpy(out, raw_.data() + offset, kUserDataSize);
    return true;
}

bool Image::read_mode2(uint32_t sector, uint8_t* out)
{
    if (!has_subheaders() || !read_raw(sector)) {
        return false;
    }
    std::memcpy(out, raw_.data() + (sector_size_ == kRawSectorSize ? kRawHeaderSize : 0), kMode2SectorSize);
    return true;
}

namespace {

bool walk_folder(Image& image, uint32_t first_sector, uint32_t size, const std::string& prefix,
                    std::vector<DiscFile>& files, int depth, std::string& error)
{
    if (depth > kDeepestFolder) {
        error = "The disc's folders are nested too deeply";
        return false;
    }
    std::vector<uint8_t> data(((size + kUserDataSize - 1) / kUserDataSize) * kUserDataSize);
    for (size_t k = 0; k * kUserDataSize < data.size(); ++k) {
        if (!image.read_user_data(first_sector + uint32_t(k), data.data() + k * kUserDataSize)) {
            error = "Could not read a folder of the disc (sector " + std::to_string(first_sector + k) + ")";
            return false;
        }
    }
    size_t pos = 0;
    while (pos < size) {
        const uint8_t length = data[pos];
        if (length == 0) {
            // A file's description never crosses into the next sector; the rest of this one is empty
            pos = (pos / kUserDataSize + 1) * kUserDataSize;
            continue;
        }
        if (length <= kName || pos + length > data.size()) {
            error = "A folder listing on the disc is damaged";
            return false;
        }
        const uint8_t* listing = data.data() + pos;
        pos += length;
        const uint8_t name_length = listing[kNameLength];
        if (kName + name_length > length) {
            error = "A folder listing on the disc is damaged";
            return false;
        }
        if (name_length == 1 && (listing[kName] == 0 || listing[kName] == 1)) {
            continue;  // "." and ".."
        }
        std::string name(reinterpret_cast<const char*>(listing + kName), name_length);
        if (size_t semicolon = name.find(';'); semicolon != std::string::npos) {
            name.resize(semicolon);
        }
        DiscFile file;
        file.path = prefix + upper(name);
        file.first_sector = read_u32(listing + kFileSector);
        file.size = read_u32(listing + kFileSize);
        // The XA part follows the name (padded to an even length), with owner ids, attributes (big endian) and "XA"
        size_t xa = kName + name_length + ((name_length % 2 == 0) ? 1u : 0u);
        if (xa + kXaRead <= length && listing[xa + kXaSignature] == 'X' && listing[xa + kXaSignature + 1] == 'A') {
            file.xa_attributes = uint16_t((listing[xa + kXaAttributes] << 8) | listing[xa + kXaAttributes + 1]);
        }
        if (listing[kFileFlags] & kIsFolder) {
            if (!walk_folder(image, file.first_sector, file.size, file.path + "/", files, depth + 1, error)) {
                return false;
            }
        } else {
            files.push_back(std::move(file));
        }
    }
    return true;
}

}  // namespace

bool list_files(Image& image, std::vector<DiscFile>& files, std::string& error)
{
    files.clear();
    uint8_t pvd[kUserDataSize];
    if (!image.read_user_data(kVolumeSector, pvd) || std::memcmp(pvd, kVolumeId, sizeof(kVolumeId)) != 0) {
        error = "The disc has no CD file system";
        return false;
    }
    const uint8_t* root = pvd + kRootFolder;
    if (!walk_folder(image, read_u32(root + kFileSector), read_u32(root + kFileSize), "", files, 0, error)) {
        return false;
    }
    std::sort(files.begin(), files.end(), [](const DiscFile& a, const DiscFile& b) { return a.first_sector < b.first_sector; });
    return true;
}

}  // namespace disc
