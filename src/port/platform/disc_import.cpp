#include "platform/disc_import.h"

#include "platform/disc_image.h"
#include "platform/sha256.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <system_error>

namespace disc_import {
namespace {

struct KnownDisc {
    const char* boot_file;
    Region region;
    bool supported;
    const char* title;
};

constexpr KnownDisc kKnownDiscs[] = {
    {"SLUS_011.40", Region::Us, true, "Mega Man Legends 2 (US)"},
    {"SLPS_027.11", Region::Japan, true, "Rockman DASH 2 Episode 2: Ooinaru Isan (Japan)"},
    {"SLPS_021.09", Region::Japan, false, "Rockman DASH 2 Episode 1: Roll-chan Kikiippatsu! no Maki (Japan)"},
    {"SLUS_900.78", Region::Us, false, "a Mega Man Legends 2 prototype"},
};

const char* const kWantedDiscs = "please import the US version (SLUS-01140) or the Japanese version (Rockman DASH 2 "
                                 "Episode 2, SLPS-02711) instead.";
const char* const kCopyAgain = " Please copy your disc again and import the new image.";

constexpr uint64_t kMegabyte = 1024 * 1024;
// Left free beyond the imported files, so the import never fills the drive to its last byte
constexpr uint64_t kSpareSpace = 64 * kMegabyte;
// Sectors read between progress reports, about half a megabyte
constexpr uint32_t kSectorsPerReport = 256;

// With no table of its files yet, the European disc is recognized by its product code and the game's program files
bool has_european_product_code(const std::string& boot_file)
{
    for (const char* prefix : {"SLES_", "SCES_", "SLED_", "SCED_"}) {
        if (boot_file.rfind(prefix, 0) == 0) {
            return true;
        }
    }
    return false;
}

template <typename File>
const File* find_file(const std::vector<File>& files, const std::string& path)
{
    for (const File& file : files) {
        if (file.path == path) {
            return &file;
        }
    }
    return nullptr;
}

bool has_this_games_files(const std::vector<disc::DiscFile>& files)
{
    return find_file(files, "COMMON/GAME.BIN") && find_file(files, "COMMON/SUBSCN.BIN");
}

bool read_disc_file(disc::Image& image, const disc::DiscFile& file, std::vector<uint8_t>& out)
{
    out.resize(size_t(file.sectors()) * disc::kUserDataSize);
    for (uint32_t k = 0; k < file.sectors(); ++k) {
        if (!image.read_user_data(file.first_sector + k, out.data() + size_t(k) * disc::kUserDataSize)) {
            return false;
        }
    }
    out.resize(file.size);
    return true;
}

// The program file named in SYSTEM.CNF, so "BOOT = cdrom:\SLUS_011.40;1" gives "SLUS_011.40"
std::string boot_file_from_system_cnf(const std::vector<uint8_t>& cnf)
{
    std::string text(cnf.begin(), cnf.end());
    size_t boot = text.find("BOOT");
    if (boot == std::string::npos) {
        return {};
    }
    size_t end = text.find_first_of("\r\n", boot);
    std::string line = text.substr(boot, end == std::string::npos ? std::string::npos : end - boot);
    size_t start = line.find_last_of("\\:");
    if (start == std::string::npos) {
        return {};
    }
    std::string name = line.substr(start + 1);
    while (!name.empty() && std::isspace(static_cast<unsigned char>(name.back()))) {
        name.pop_back();
    }
    return DataFolder::normalize_path(name);
}

// `expected` lists the files the disc must have (the tests' made-up discs); without it, the retail disc's
bool identify_open_image(disc::Image& image, const std::vector<disc::DiscFile>& files,
                         const std::vector<DataFolder::File>* expected, DiscInfo& info, std::string& error)
{
    info = DiscInfo{};
    const disc::DiscFile* cnf = find_file(files, "SYSTEM.CNF");
    std::vector<uint8_t> data;
    if (!cnf || !read_disc_file(image, *cnf, data)) {
        error = "This is not a PlayStation disc (it has no SYSTEM.CNF). The PC version is unsupported: please import "
                "the PS1 version instead.";
        return false;
    }
    info.boot_file = boot_file_from_system_cnf(data);
    for (const KnownDisc& known : kKnownDiscs) {
        if (info.boot_file != known.boot_file) {
            continue;
        }
        info.known = true;
        info.supported = known.supported;
        info.region = known.region;
        info.title = known.title;
        if (known.supported) {
            const std::vector<DataFolder::File> retail = expected ? *expected : DataFolder::retail_files(known.region);
            const DataFolder::File* original = find_file(retail, info.boot_file);
            const disc::DiscFile* program = find_file(files, info.boot_file);
            if (original && program && read_disc_file(image, *program, data)) {
                info.retail = Sha256::hex_of(data.data(), data.size()) == original->sha256;
            }
        }
        return true;
    }
    if (has_european_product_code(info.boot_file) && has_this_games_files(files)) {
        info.known = true;
        info.region = Region::Europe;
        info.title = "Mega Man Legends 2 (Europe)";
        return true;
    }
    info.title = "an unknown PlayStation disc";
    return true;
}

enum class ReadEnd { Done, Stopped, ReadError };

// Reads a file of the disc as the import stores it, an ordinary file's data cut to its size or a voice file's whole
// sectors, and hands its bytes to `take` a sector at a time. `take` returns false to stop.
ReadEnd read_as_stored(disc::Image& image, uint32_t first_sector, uint32_t sectors, uint64_t size, bool voices,
                       const std::function<bool(const uint8_t*, size_t)>& take)
{
    std::vector<uint8_t> sector(disc::kMode2SectorSize);
    uint64_t left = size;
    for (uint32_t k = 0; k < sectors; ++k) {
        if (!image.read_mode2(first_sector + k, sector.data())) {
            return ReadEnd::ReadError;
        }
        const uint8_t* bytes = sector.data();
        size_t count = disc::kMode2SectorSize;
        if (!voices) {
            bytes += disc::kSubheaderSize;
            count = size_t(std::min<uint64_t>(disc::kUserDataSize, left));
            left -= count;
        }
        if (!take(bytes, count)) {
            return ReadEnd::Stopped;
        }
    }
    return ReadEnd::Done;
}

std::string could_not_read(const std::string& path)
{
    return "Could not read the file " + path + " from the disc image.";
}

// False when the image ends before the file does
bool image_holds(const disc::Image& image, uint32_t first_sector, uint32_t sectors, const std::string& path,
                 std::string& error)
{
    if (uint64_t(first_sector) + sectors <= image.sector_count()) {
        return true;
    }
    error = "The disc image is incomplete: it ends before the file " + path + " does.";
    return false;
}

// Before anything is copied, the disc must hold the expected files, each at its place and of its size, and no others
Problem check_layout(const disc::Image& image, const std::vector<disc::DiscFile>& files,
                     const std::vector<DataFolder::File>& expected, std::string& error)
{
    std::vector<bool> found(expected.size(), false);
    for (const disc::DiscFile& file : files) {
        if (file.xa_attributes & disc::kXaCdAudio) {
            continue;  // ZNULL.DAT, which points at the silent CD audio track, isn't copied
        }
        const DataFolder::File* wanted = find_file(expected, file.path);
        if (!wanted) {
            error = "The disc image looks modified: it has a file the original disc doesn't have (" + file.path +
                    "). This is unsupported: please import a copy of the original disc instead.";
            return Problem::Modified;
        }
        if (wanted->disc_sector != file.first_sector || wanted->sectors != file.sectors() ||
            (wanted->kind == DataFolder::Kind::Ordinary && wanted->bytes != file.size)) {
            error = "The disc image looks damaged or modified: the file " + file.path +
                    " is not the same as on the original disc." + kCopyAgain;
            return Problem::Damaged;
        }
        found[size_t(wanted - expected.data())] = true;
    }
    const size_t missing = size_t(std::count(found.begin(), found.end(), false));
    if (missing) {
        const DataFolder::File& first = expected[size_t(std::find(found.begin(), found.end(), false) - found.begin())];
        error = "The disc image looks damaged: " + std::to_string(missing) + (missing == 1 ? " file" : " files") +
                " of the original disc " + (missing == 1 ? "is" : "are") + " missing (" + first.path +
                (missing == 1 ? ")." : " and others).") + kCopyAgain;
        return Problem::Damaged;
    }
    for (const DataFolder::File& file : expected) {
        if (!image_holds(image, file.disc_sector, file.sectors, file.path, error)) {
            error += kCopyAgain;
            return Problem::Damaged;
        }
    }
    return Problem::None;
}

bool remove_folder(const std::filesystem::path& folder, std::string& error)
{
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    if (ec) {
        error = "Could not remove " + folder.string() + ": " + ec.message();
        return false;
    }
    return true;
}

// The import's temporary folder, removed when the import ends unless it was moved into place
class TemporaryFolder {
public:
    explicit TemporaryFolder(std::filesystem::path path) : path_(std::move(path)) {}
    ~TemporaryFolder()
    {
        if (!kept_) {
            std::error_code ec;
            std::filesystem::remove_all(path_, ec);
        }
    }
    void keep() { kept_ = true; }

private:
    std::filesystem::path path_;
    bool kept_ = false;
};

// Only the US or the Japanese disc as it was sold can be imported, copied with its cutscene voices
Problem check_disc(const disc::Image& image, const DiscInfo& info, std::string& error)
{
    if (!info.known) {
        error = "This disc (program file " + (info.boot_file.empty() ? std::string("unknown") : info.boot_file) +
                ") is not Mega Man Legends 2: " + kWantedDiscs;
        return Problem::OtherGame;
    }
    if (info.region == Region::Europe) {
        error = "This is the European version of Mega Man Legends 2. This is unsupported: please import the US or "
                "Japanese version instead.";
        return Problem::European;
    }
    if (!info.supported) {
        error = "This is " + info.title + ". This is unsupported: " + kWantedDiscs;
        return Problem::OtherDisc;
    }
    if (!info.retail) {
        error = "This looks like " + info.title + ", but its program file is not the same as on the original disc (a "
                "modified disc or another revision). This is unsupported: please import a copy of the original disc "
                "instead.";
        return Problem::Modified;
    }
    if (!image.has_subheaders()) {
        error = "This image stores only 2048 bytes per sector, which loses the cutscene voices. This is unsupported: "
                "please import a BIN/CUE copy of the disc (2352 bytes per sector) instead.";
        return Problem::NoVoices;
    }
    return Problem::None;
}

// The data folder, made if it isn't there, with room for the import's `bytes`
Problem make_data_folder(const std::filesystem::path& folder, uint64_t bytes, std::string& error)
{
    std::error_code ec;
    std::filesystem::create_directories(folder, ec);
    if (ec) {
        error = "Could not create the data folder " + folder.string() + ": " + ec.message();
        return Problem::CantWrite;
    }
    if (auto space = std::filesystem::space(folder, ec); !ec && space.available < bytes + kSpareSpace) {
        error = "Not enough free space for the import: it needs about " + std::to_string(bytes / kMegabyte) +
                " MB in " + folder.string() + ".";
        return Problem::NoSpace;
    }
    return Problem::None;
}

// Copies a file of the disc into `folder` and checks it, or says in `result` why the import ends there
bool copy_file(disc::Image& image, const DataFolder::File& file, const std::filesystem::path& folder,
               const Options& options, Progress& progress, Result& result)
{
    progress.current_file = file.path;
    const std::filesystem::path out_path = folder / std::filesystem::path(file.path);
    std::error_code ec;
    std::filesystem::create_directories(out_path.parent_path(), ec);
    std::ofstream out(out_path, std::ios::binary | std::ios::trunc);
    if (!out) {
        result.problem = Problem::CantWrite;
        result.message = "Could not write " + out_path.string();
        return false;
    }
    Sha256 hash;
    uint64_t written = 0;
    uint32_t sectors_read = 0;
    const ReadEnd end = read_as_stored(
        image, file.disc_sector, file.sectors, file.bytes, file.kind == DataFolder::Kind::XaAudio,
        [&](const uint8_t* bytes, size_t count) {
            if (options.cancel && *options.cancel) {
                return false;
            }
            hash.update(bytes, count);
            out.write(reinterpret_cast<const char*>(bytes), std::streamsize(count));
            written += count;
            progress.done_bytes += count;
            if (options.on_progress && sectors_read++ % kSectorsPerReport == 0) {
                options.on_progress(progress);
            }
            return true;
        });
    if (end == ReadEnd::Stopped) {
        result.outcome = Outcome::Canceled;
        result.message = "The import was canceled.";
        return false;
    }
    if (end == ReadEnd::ReadError) {
        result.problem = Problem::Damaged;
        result.message = could_not_read(file.path);
        return false;
    }
    if (!out.flush()) {
        result.problem = Problem::CantWrite;
        result.message = "Could not write " + out_path.string() + " (is the drive full?)";
        return false;
    }
    if (written != file.bytes || hash.finish_hex() != file.sha256) {
        result.problem = Problem::Damaged;
        result.message = "The disc image looks damaged: the file " + file.path +
                         " is not the same as on the original disc." + kCopyAgain;
        return false;
    }
    return true;
}

// Moves the imported files to `target`, where an earlier import is removed only once they are in place
Problem move_into_place(const std::filesystem::path& imported, const std::filesystem::path& target, std::string& error)
{
    const std::filesystem::path earlier = target.string() + ".old";
    if (!remove_folder(earlier, error)) {
        return Problem::CantWrite;
    }
    std::error_code ec;
    const bool replacing = std::filesystem::exists(target, ec);
    if (replacing) {
        std::filesystem::rename(target, earlier, ec);
        if (ec) {
            error = "Could not move the earlier import in " + target.string() + " aside: " + ec.message();
            return Problem::CantWrite;
        }
    }
    std::filesystem::rename(imported, target, ec);
    if (ec) {
        error = "Could not move the imported files into " + target.string() + ": " + ec.message();
        if (replacing) {
            std::filesystem::rename(earlier, target, ec);  // the earlier import goes back
        }
        return Problem::CantWrite;
    }
    if (replacing) {
        std::filesystem::remove_all(earlier, ec);  // if this fails, the next import removes it
    }
    return Problem::None;
}

}  // namespace

bool identify(const std::filesystem::path& image_path, DiscInfo& info, std::string& error)
{
    disc::Image image;
    std::vector<disc::DiscFile> files;
    return image.open(image_path, error) && disc::list_files(image, files, error) &&
           identify_open_image(image, files, nullptr, info, error);
}

Result import_disc(const std::filesystem::path& image_path, const Options& options)
{
    Result result;
    disc::Image image;
    std::vector<disc::DiscFile> files;
    DiscInfo info;
    if (!image.open(image_path, result.message) || !disc::list_files(image, files, result.message)) {
        result.problem = Problem::Unreadable;
        return result;
    }
    if (!identify_open_image(image, files, options.expected_files, info, result.message)) {
        result.problem = Problem::OtherGame;
        return result;
    }
    result.region = info.region;
    result.problem = check_disc(image, info, result.message);
    if (result.problem != Problem::None) {
        return result;
    }

    const std::vector<DataFolder::File> expected =
        options.expected_files ? *options.expected_files : DataFolder::retail_files(info.region);
    const std::filesystem::path target = options.data_root / region_folder_name(info.region);
    if (!options.replace_existing && DataFolder::has_files(target, expected)) {
        result.outcome = Outcome::AlreadyImported;
        result.message = std::string("The ") + region_display_name(info.region) + " data is already imported.";
        return result;
    }
    result.problem = check_layout(image, files, expected, result.message);
    if (result.problem != Problem::None) {
        return result;
    }
    uint64_t total_bytes = 0;
    for (const DataFolder::File& file : expected) {
        total_bytes += file.bytes;
    }
    result.problem = make_data_folder(options.data_root, total_bytes, result.message);
    if (result.problem != Problem::None) {
        return result;
    }

    // A folder left by an import that was cut off goes first
    const std::filesystem::path temp = target.string() + ".importing";
    if (!remove_folder(temp, result.message)) {
        result.problem = Problem::CantWrite;
        return result;
    }
    TemporaryFolder temp_folder(temp);
    Progress progress;
    progress.total_bytes = total_bytes;
    for (const DataFolder::File& file : expected) {
        if (!copy_file(image, file, temp, options, progress, result)) {
            return result;
        }
    }
    result.problem = move_into_place(temp, target, result.message);
    if (result.problem != Problem::None) {
        return result;
    }
    temp_folder.keep();
    if (options.on_progress) {
        progress.current_file.clear();
        options.on_progress(progress);
    }
    result.outcome = Outcome::Imported;
    result.message = std::string("Imported the ") + region_display_name(info.region) + " data: " +
                     std::to_string(expected.size()) + " files into " + target.string() + ".";
    return result;
}

bool describe_disc(const std::filesystem::path& image_path, std::vector<DataFolder::File>& out, std::string& error)
{
    out.clear();
    disc::Image image;
    std::vector<disc::DiscFile> files;
    if (!image.open(image_path, error) || !disc::list_files(image, files, error)) {
        return false;
    }
    if (!image.has_subheaders()) {
        error = "This image stores only 2048 bytes per sector, so the cutscene voices can't be told apart.";
        return false;
    }
    std::vector<uint8_t> sector(disc::kMode2SectorSize);
    for (const disc::DiscFile& file : files) {
        if (file.xa_attributes & disc::kXaCdAudio) {
            continue;
        }
        if (!image_holds(image, file.first_sector, file.sectors(), file.path, error)) {
            return false;
        }
        // The disc's listing marks the voice files, and a file it calls ordinary that holds voice sectors counts too
        bool voices = (file.xa_attributes & (disc::kXaForm2 | disc::kXaInterleaved)) != 0;
        for (uint32_t k = 0; !voices && k < file.sectors(); ++k) {
            if (!image.read_mode2(file.first_sector + k, sector.data())) {
                error = could_not_read(file.path);
                return false;
            }
            voices = (sector[disc::kSubmodeByte] & disc::kSubmodeForm2) != 0;
        }
        Sha256 hash;
        uint64_t bytes = 0;
        auto take = [&](const uint8_t* data, size_t count) {
            hash.update(data, count);
            bytes += count;
            return true;
        };
        if (read_as_stored(image, file.first_sector, file.sectors(), file.size, voices, take) != ReadEnd::Done) {
            error = could_not_read(file.path);
            return false;
        }
        out.push_back({file.path, voices ? DataFolder::Kind::XaAudio : DataFolder::Kind::Ordinary, file.first_sector,
                       file.sectors(), uint32_t(bytes), hash.finish_hex()});
    }
    return true;
}

}  // namespace disc_import
