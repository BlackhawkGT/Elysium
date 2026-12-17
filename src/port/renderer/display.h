#pragma once
// How the window shows the game (window, borderless or fullscreen), at which resolution, and the multiple of the
// PS1's resolution drawn.
#include "platform/settings.h"

#include <utility>
#include <vector>

struct SDL_Window;

// The resolutions the screen the window is on offers, from 480 lines up, the smallest first
std::vector<std::pair<int, int>> screen_resolutions(SDL_Window* window);
std::pair<int, int> screen_resolution(SDL_Window* window);
// In fullscreen the screen switches to the resolution chosen
void show_window(SDL_Window* window, const Settings& settings);
// The multiple of the PS1's resolution to draw at, from the window's size or chosen resolution and the internal
// resolution, and across also from how much wider than 4:3 the window is.
void draw_scales(SDL_Window* window, const Settings& settings, int& scale_x, int& scale_y);
