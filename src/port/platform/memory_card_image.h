#pragma once
// The game's saves on a PS1 memory card image, as emulators keep them (.mcd, .mcr, .srm), or in one exported save (.mcs)
#include <cstddef>
#include <filesystem>
#include <map>
#include <vector>

namespace memory_card_image {

// What WriteSaveGame writes, at the start of the save's block on the card
constexpr size_t kSaveSize = 3072;
// The PS1's save lists show this many
constexpr int kSaveSlots = 5;

// By save slot, from 0
using Saves = std::map<int, std::vector<char>>;

// None when the file isn't a card or has no saves of this game
Saves read(const std::filesystem::path& path);
std::vector<char> make(const std::vector<std::vector<char>>& saves, bool japanese);

}  // namespace memory_card_image
