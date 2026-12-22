#pragma once

#include <cstdint>

struct SubScreenMenu;

// The options page's screen for the player's keys, mouse buttons and gamepad controls, one row per action
namespace controls_screen {

void open();
void close();
bool is_open();
void run();
void draw(SubScreenMenu* menu);

}  // namespace controls_screen
