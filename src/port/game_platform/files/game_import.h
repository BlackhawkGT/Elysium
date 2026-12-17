#pragma once
// Imports the other version's disc from the options page while the game runs, for the language settings to choose.
#include "platform/disc_import.h"

#include <filesystem>

struct SDL_Window;

namespace game_import {

void connect(SDL_Window* window, const std::filesystem::path& data_root);

// Asks for the file picker, which update() opens; the import starts once a disc image is chosen
void start();
bool choosing();
bool copying();
int percent();
const disc_import::Result* last();

// Runs between frames on the main thread, opens the file picker start() asked for and takes in a disc; true if one did
bool update();

// At the game's end; an import still running removes what it had copied
void stop();

}  // namespace game_import
