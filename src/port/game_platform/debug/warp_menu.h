#pragma once
// The warp menu (F2), for testing, with every area by its place's name and the places MegaMan recently came
// into an area at
#include <string>

union SDL_Event;
class VulkanRenderer;

namespace warp_menu {

void load(const std::string& path);
// After each of the game's frames, keeps the place where MegaMan came into another area, once he is in play there
void note_frame();
bool is_open();
// Takes the menu's keys and the mouse while it is open; true when the event was the menu's
bool handle(const SDL_Event& event);
// The game waits while the menu is open, and until the keys that closed it are let go
bool holds_game();
void draw(VulkanRenderer& renderer);

}  // namespace warp_menu
