#pragma once
// The game's data folder holds the files the import copied from the player's PS1 disc, one folder per version
// (data/us, data/jp) under their disc paths. Voice files keep whole 2336-byte sectors, the others are cut to size.
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

// The European disc is recognized but not imported yet.
enum class Region { Us, Japan, Europe };

// The folder inside the data folder, "us", "jp" or "eu"
const char* region_folder_name(Region region);
const char* region_display_name(Region region);

// The "data" folder next to the program
std::filesystem::path default_data_root();

class DataFolder {
public:
    enum class Kind { Ordinary, XaAudio };

    struct File {
        std::string path;          // disc path, upper case with '/', such as "XA/COM_18.XA"
        Kind kind = Kind::Ordinary;
        uint32_t disc_sector = 0;  // where the file started on the disc
        uint32_t sectors = 0;
        uint32_t bytes = 0;        // size of the imported file
        std::string sha256;
    };

    static constexpr uint32_t kXaSectorSize = 2336;

    // The files of a version's retail disc, as the import stores them (none for the European disc yet)
    static std::vector<File> retail_files(Region region);
    // The retail disc's program file, "SLUS_011.40" or "SLPS_027.11"
    static const char* program_file(Region region);

    // Does <data_root>/<version> hold every file of the version at its size? If not, `problem` gets a message.
    static bool is_imported(const std::filesystem::path& data_root, Region region, std::string* problem = nullptr);
    // The same check for a folder and a list of files. `missing` gets the first file that is missing or the wrong size.
    static bool has_files(const std::filesystem::path& folder, const std::vector<File>& files,
                          std::string* missing = nullptr);

    bool open(const std::filesystem::path& data_root, Region region, std::string& error);
    // A data folder holding other files than the retail disc's, for the tests' made-up discs
    bool open(const std::filesystem::path& data_root, Region region, std::vector<File> files, std::string& error);
    Region region() const { return region_; }
    const char* boot_file() const { return program_file(region_); }  // the disc's program file
    const std::filesystem::path& folder() const { return folder_; }
    const std::vector<File>& files() const { return files_; }

    // Finds a file by its disc path. Case doesn't matter and '\' works for '/'.
    const File* find(std::string_view path) const;

    bool read_file(std::string_view path, std::vector<uint8_t>& out) const;
    // Whole sectors [first, first + count) of an XA audio file, 2336 bytes each
    bool read_xa_sectors(std::string_view path, uint32_t first, uint32_t count, std::vector<uint8_t>& out) const;

    // Writes a disc path the way the tables store it, so "\\DAT\\st00.bin;1" becomes "DAT/ST00.BIN"
    static std::string normalize_path(std::string_view path);

private:
    Region region_ = Region::Us;
    std::filesystem::path folder_;
    std::vector<File> files_;
};
