#include "renderer/display.h"

#include "renderer/ps1_frame.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <set>

namespace {

std::pair<int, int> pixels_of(const SDL_DisplayMode& mode)
{
    const float density = mode.pixel_density > 0 ? mode.pixel_density : 1.0f;
    return {int(std::lround(float(mode.w) * density)), int(std::lround(float(mode.h) * density))};
}

}  // namespace

std::vector<std::pair<int, int>> screen_resolutions(SDL_Window* window)
{
    std::set<std::pair<int, int>> sizes;
    int count = 0;
    SDL_DisplayMode** modes = SDL_GetFullscreenDisplayModes(SDL_GetDisplayForWindow(window), &count);
    for (int i = 0; modes && i < count; ++i) {
        const std::pair<int, int> size = pixels_of(*modes[i]);
        if (size.second >= 480) {
            sizes.insert(size);
        }
    }
    SDL_free(modes);
    sizes.insert(screen_resolution(window));
    return {sizes.begin(), sizes.end()};
}

std::pair<int, int> screen_resolution(SDL_Window* window)
{
    const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window));
    return mode ? pixels_of(*mode) : std::pair<int, int>(1280, 960);
}

void show_window(SDL_Window* window, const Settings& settings)
{
    // Fullscreen takes the screen's fastest mode of the resolution chosen
    SDL_DisplayMode exclusive{};
    bool found = false;
    if (settings.display == Display::kFullscreen) {
        const std::pair<int, int> wanted = settings.width > 0 && settings.height > 0
                                               ? std::pair<int, int>(settings.width, settings.height)
                                               : screen_resolution(window);
        int count = 0;
        SDL_DisplayMode** modes = SDL_GetFullscreenDisplayModes(SDL_GetDisplayForWindow(window), &count);
        for (int i = 0; modes && i < count && !found; ++i) {
            if (pixels_of(*modes[i]) == wanted) {
                exclusive = *modes[i];
                found = true;
            }
        }
        SDL_free(modes);
    }
    SDL_SetWindowFullscreenMode(window, found ? &exclusive : nullptr);
    SDL_SetWindowFullscreen(window, settings.display != Display::kWindowed);
}

void draw_scales(SDL_Window* window, const Settings& settings, int& scale_x, int& scale_y)
{
    int window_width = 0, window_height = 0;
    SDL_GetWindowSizeInPixels(window, &window_width, &window_height);
    std::pair<int, int> size = screen_resolution(window);
    if (settings.display == Display::kWindowed && window_height > 0) {
        size = {window_width, window_height};
    } else if (settings.width > 0 && settings.height > 0) {
        size = {settings.width, settings.height};
    }
    auto at_least = [](int64_t amount, int64_t per) { return int((amount + per - 1) / per); };
    // The internal resolution is a percentage of the screen's lines, and the PS1 shows 240 lines
    const int64_t hundredths_of_lines = int64_t(size.second) * std::clamp(settings.internal_resolution, 25, 200);
    scale_y = settings.scale > 0 ? settings.scale : std::max(1, at_least(hundredths_of_lines, 100 * PS1_FRAME_HEIGHT));
    const int64_t width = window_height > 0 ? window_width : size.first;
    const int64_t height = window_height > 0 ? window_height : size.second;
    // Wider by as much as the screen is wider than 4:3
    const bool wider = settings.widescreen && height > 0 && 3 * width > 4 * height;
    scale_x = wider ? at_least(int64_t(scale_y) * 3 * width, 4 * height) : scale_y;
}
