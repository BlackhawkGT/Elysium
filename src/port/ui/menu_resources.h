#pragma once
// The launcher menu's few pieces of the game, built into the program since the menu shows before any import.
// They are background.png, arrow.png, and cursor.wav, confirm.wav and back.wav (16-bit mono at the game's volume).
#include "platform/data_folder.h"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

struct MenuSound {
    std::vector<int16_t> samples;  // mono
    int sample_rate = 44100;
};

struct MenuImage {
    int width = 0, height = 0;
    std::vector<uint32_t> rgba;  // red in the low byte; alpha 0 where the game's image is see-through
};

struct MenuResources {
    // Their size in PS1 pixels, however large the files are
    static constexpr int kTileSize = 64;
    static constexpr int kArrowSize = 26;
    MenuImage background, arrow;
    MenuSound cursor, confirm, back;
};

// Takes the pieces out of an imported data folder (the US or the Japanese disc's)
bool extract_menu_resources(const DataFolder& data, MenuResources& out, std::string& error);
bool save_menu_resources(const MenuResources& resources, const std::filesystem::path& folder, std::string& error);
// `file` gives a piece's bytes by its name ("background.png"), empty when there is none
bool read_menu_resources(const std::function<std::span<const uint8_t>(std::string_view name)>& file,
                         MenuResources& resources, std::string& error);
