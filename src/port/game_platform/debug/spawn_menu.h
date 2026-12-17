#pragma once
// The spawn menu (F4), for testing, with every object type the stage and the common code have
#include <cstdint>

union SDL_Event;
class VulkanRenderer;

namespace spawn_menu {

// Nothing is kept until the menu is turned on
void turn_on();
// Before an object's update, keeps it as it is when this is its first
void keep_object(const void* object, uint32_t generation);
bool is_open();
// Takes the menu's keys and the mouse while it is open; true when the event was the menu's
bool handle(const SDL_Event& event);
// The game waits while the menu is open, and until the keys that closed it are let go
bool holds_game();
void draw(VulkanRenderer& renderer);

}  // namespace spawn_menu
