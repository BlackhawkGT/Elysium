#include "platform/data_folder.h"

#include "platform/retail_disc_files.h"

#include <cctype>
#include <cstdio>
#include <fstream>
#include <iterator>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

const char* region_folder_name(Region region)
{
    switch (region) {
    case Region::Japan:
        return "jp";
    case Region::Europe:
        return "eu";
    default:
        return "us";
    }
}

const char* region_display_name(Region region)
{
    switch (region) {
    case Region::Japan:
        return "Japanese (Japanese disc)";
    case Region::Europe:
        return "English (European disc)";
    default:
        return "English (US disc)";
    }
}

std::filesystem::path default_data_root()
{
#ifdef _WIN32
    wchar_t buffer[32768];
    DWORD length = GetModuleFileNameW(nullptr, buffer, DWORD(std::size(buffer)));
    std::filesystem::path program(std::wstring(buffer, length));
#elif defined(__APPLE__)
    char buffer[4096] = {};
    uint32_t length = sizeof(buffer);
    std::filesystem::path program;
    if (_NSGetExecutablePath(buffer, &length) == 0) {
        std::error_code ec;
        program = std::filesystem::weakly_canonical(buffer, ec);
    }
#else
    std::error_code ec;
    std::filesystem::path program = std::filesystem::read_symlink("/proc/self/exe", ec);
#endif
    return program.parent_path() / "data";
}

std::string DataFolder::normalize_path(std::string_view path)
{
    std::string out;
    for (char c : path) {
        if (c == '\\') {
            c = '/';
        }
        if (c == ';') {
            break;  // version suffix ";1"
        }
        if (c == '/' && out.empty()) {
            continue;
        }
        out += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}

std::vector<DataFolder::File> DataFolder::retail_files(Region region)
{
    const RetailDiscFile* table = region == Region::Us      ? kUsDiscFiles
                                  : region == Region::Japan ? kJapaneseDiscFiles
                                                            : nullptr;
    const size_t count = region == Region::Us ? kUsDiscFileCount : region == Region::Japan ? kJapaneseDiscFileCount : 0;
    std::vector<File> files;
    for (size_t i = 0; i < count; ++i) {
        const RetailDiscFile& r = table[i];
        files.push_back({r.path, r.voices ? Kind::XaAudio : Kind::Ordinary, r.first_sector, r.sectors, r.bytes,
                         r.sha256});
    }
    return files;
}

const char* DataFolder::program_file(Region region)
{
    switch (region) {
    case Region::Us:
        return "SLUS_011.40";
    case Region::Japan:
        return "SLPS_027.11";
    default:
        return "";
    }
}

bool DataFolder::has_files(const std::filesystem::path& folder, const std::vector<File>& files, std::string* missing)
{
    // Only the sizes, which is quick enough for every start
    for (const File& f : files) {
        std::error_code ec;
        const uintmax_t size = std::filesystem::file_size(folder / std::filesystem::path(f.path), ec);
        if (ec || size != f.bytes) {
            if (missing) {
                *missing = f.path;
            }
            return false;
        }
    }
    return !files.empty();
}

bool DataFolder::is_imported(const std::filesystem::path& data_root, Region region, std::string* problem)
{
    const std::filesystem::path folder = data_root / region_folder_name(region);
    std::error_code ec;
    if (!std::filesystem::is_directory(folder, ec)) {
        return false;
    }
    std::string missing;
    if (has_files(folder, retail_files(region), &missing)) {
        return true;
    }
    if (problem && !missing.empty()) {
        *problem = "Some of the imported files are missing or damaged (" + missing + "). Please import your " +
                   (region == Region::Japan ? "Japanese" : "US") + " disc again.";
    }
    return false;
}

bool DataFolder::open(const std::filesystem::path& data_root, Region region, std::string& error)
{
    return open(data_root, region, retail_files(region), error);
}

bool DataFolder::open(const std::filesystem::path& data_root, Region region, std::vector<File> files,
                      std::string& error)
{
    region_ = region;
    folder_ = data_root / region_folder_name(region);
    files_ = std::move(files);
    std::string missing;
    if (!has_files(folder_, files_, &missing)) {
        error = missing.empty() ? "There is no list of files for this disc"
                                : "No complete import in " + folder_.string() + " (" + missing + " is missing)";
        return false;
    }
    return true;
}

const DataFolder::File* DataFolder::find(std::string_view path) const
{
    const std::string wanted = normalize_path(path);
    for (const File& e : files_) {
        if (e.path == wanted) {
            return &e;
        }
    }
    return nullptr;
}

bool DataFolder::read_file(std::string_view path, std::vector<uint8_t>& out) const
{
    const File* e = find(path);
    if (!e) {
        return false;
    }
    std::ifstream in(folder_ / std::filesystem::path(e->path), std::ios::binary);
    out.resize(e->bytes);
    return in && in.read(reinterpret_cast<char*>(out.data()), std::streamsize(out.size()));
}

bool DataFolder::read_xa_sectors(std::string_view path, uint32_t first, uint32_t count,
                                 std::vector<uint8_t>& out) const
{
    const File* e = find(path);
    if (!e || e->kind != Kind::XaAudio || first + count > e->sectors || first + count < first) {
        return false;
    }
    std::ifstream in(folder_ / std::filesystem::path(e->path), std::ios::binary);
    in.seekg(std::streamoff(first) * kXaSectorSize);
    out.resize(size_t(count) * kXaSectorSize);
    return in && in.read(reinterpret_cast<char*>(out.data()), std::streamsize(out.size()));
}
