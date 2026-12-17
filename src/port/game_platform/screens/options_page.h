#pragma once
// The sub-screen's options page, in place of the game's own, on 6 pages chosen in the left column
#include "platform/settings.h"

#include <utility>
#include <vector>

namespace options_page {

// Gives the page the settings in use, which the command line can change, and what the screen and graphics card offer
void connect(Settings& settings, std::vector<std::pair<int, int>> resolutions, std::pair<int, int> screen,
             Renderer newest_renderer);
// Whether the page changed any of the settings since the last call; the game loop then puts them in use and saves them
bool take_changes();

}  // namespace options_page
