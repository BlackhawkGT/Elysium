#pragma once
// The one-time import works out which version a PS1 disc image is and copies the game's files into data/us or data/jp.
// Only the retail US and Japanese discs are taken, and each file is checked against the tables built into the program.
#include "platform/data_folder.h"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace disc_import {

struct Progress {
    uint64_t done_bytes = 0;
    uint64_t total_bytes = 0;
    std::string current_file;
};

struct Options {
    std::filesystem::path data_root;
    // Import again even if this version's data is already there
    bool replace_existing = false;
    // Called now and then while files are copied (from the thread that runs the import)
    std::function<void(const Progress&)> on_progress;
    // Set to true from another thread to stop the import; it then leaves nothing behind
    const std::atomic<bool>* cancel = nullptr;
    // The files the disc must have instead of the retail disc's, for the tests' made-up discs
    const std::vector<DataFolder::File>* expected_files = nullptr;
};

enum class Outcome { Imported, AlreadyImported, Canceled, Failed };

// Why an import failed, for a menu with room for a few words only
enum class Problem {
    None,
    Unreadable,
    OtherGame,   // not a PS1 disc of this game
    OtherDisc,   // Rockman DASH 2 Episode 1 or a prototype
    European,    // recognized, not imported yet
    Modified,    // its program file, or a file the original disc doesn't have
    NoVoices,    // a plain .iso, which has lost the cutscene voices
    Damaged,     // files missing, changed or unreadable, or the image cut short
    NoSpace,
    CantWrite,
};

struct Result {
    Outcome outcome = Outcome::Failed;
    Problem problem = Problem::None;
    Region region = Region::Us;
    std::string message;  // for the player, what happened, or what went wrong and what to do about it

    // The disc's files are in the data folder, copied now or before
    bool imported() const { return outcome == Outcome::Imported || outcome == Outcome::AlreadyImported; }
};

// What a disc image holds, found without importing anything
struct DiscInfo {
    bool known = false;      // a disc this program recognizes
    bool supported = false;  // one it imports, the US disc or the Japanese Episode 2 disc
    bool retail = false;     // its program file is the retail one
    Region region = Region::Us;
    std::string boot_file;   // the program file named in SYSTEM.CNF, e.g. "SLUS_011.40"
    std::string title;
};
bool identify(const std::filesystem::path& image, DiscInfo& info, std::string& error);

Result import_disc(const std::filesystem::path& image, const Options& options);

// Every file of a disc image as the import stores it (all but the CD audio file), with its place and fingerprint, for
// mml2-import --write-disc-table. Reads the whole disc.
bool describe_disc(const std::filesystem::path& image, std::vector<DataFolder::File>& files, std::string& error);

}  // namespace disc_import
