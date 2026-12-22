#pragma once
// The game's files from the imported PS1 data, and its saves as files in the saves folder, one for each save slot.
#include "renderer/game_renderer.h"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

class DataFolder;
enum class Language : uint8_t;
namespace disc_container {
struct Chunk;
}

namespace game_data {

struct Discs {
    const DataFolder* english = nullptr;
    const DataFolder* japanese = nullptr;
};

// Sets up where the files come from, where the images go and where saves are kept, before the game starts.
void connect(const Discs& discs, GameRenderer& renderer, const std::filesystem::path& saves);

// Hands a save to the saves' thread to write into its slot's file. Reading that slot gives the new save at once.
void write_save(int slot, const char* data, uint32_t size);
enum class WriteResult : uint8_t { kUnderWay, kWritten, kFailed };
// The result of the last save handed to write_save, under way until its file is written
WriteResult last_write_result();

// Both run in the background, and last_card_result tells how it went
void import_saves(const std::filesystem::path& card);
void export_saves(const std::filesystem::path& card, const std::vector<int>& slots, bool japanese);
enum class CardResult : uint8_t { kUnderWay, kDone, kNothingNew, kFailed };
CardResult last_card_result();

// The text's, voices' and maps' discs each supply their files, and a language without a disc takes the other one.
// A change applies at once, except the maps, which change with the next load of their file.
void use_languages(Language text, Language voices, Language maps);
bool imported(Language language);
// The languages in use stay as they are
void add_disc(Language language, const DataFolder& disc);
// The languages in use, which use_languages may have turned to the other one
Language text_language();
Language voice_language();
Language map_language();
const DataFolder& text_disc();
const DataFolder& voice_disc();

// Reads one of the game's files by its number, or `size` bytes from its sector, and puts its chunks where the PS1 does
void load_file(unsigned number);
void load_file_part(unsigned number, uint32_t sector, uint32_t size);

// Puts an image chunk's palette and image into video memory, except the parts that `keep` covers
void upload_image(const disc_container::Chunk& chunk, const std::vector<PixelRect>& keep = {});

// A rectangle of video memory as the first file image covering all of it puts it there; false when none does
bool video_memory_of(const std::string& path, int x, int y, int width, int height, std::vector<uint16_t>& pixels);

}  // namespace game_data
