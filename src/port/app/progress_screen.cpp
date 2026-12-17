#include "app/progress_screen.h"

#include "renderer/vulkan_renderer.h"
#include "ui/font.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>

namespace {

void draw(VulkanRenderer& renderer, const ui::Font& font, std::string_view title, int percent)
{
    Overlay& overlay = renderer.overlay();
    const VkExtent2D size = renderer.window_size();
    const float window_w = float(size.width), window_h = float(size.height);
    constexpr float kSmall = 0.5f;
    const std::string text = std::string(title) + "  " + std::to_string(percent) + "%";
    // What lies behind at half brightness, so the text stands out
    overlay.add_rectangle(0, 0, window_w, window_h, {0, 0, 0, 128}, {0, 0, 0, 128});
    const float middle = std::round(window_h / 2);
    overlay.add_text(std::round((window_w - font.measure(text) * kSmall) / 2), middle - font.line_height() * 0.4f, text,
                     {230, 230, 230, 255}, kSmall);
    const float bar_w = std::round(window_w * 0.3f), bar_h = std::max(2.0f, std::round(font.line_height() * 0.12f));
    const float left = std::round((window_w - bar_w) / 2), top = middle + font.line_height() * 0.1f;
    overlay.add_rounded_rectangle(left, top, left + bar_w, top + bar_h, bar_h / 2, {255, 255, 255, 40},
                                  {255, 255, 255, 40});
    overlay.add_rounded_rectangle(left, top, left + bar_w * float(percent) / 100, top + bar_h, bar_h / 2,
                                  {230, 230, 230, 255}, {230, 230, 230, 255});
}

bool run_steps(SDL_Window* window, VulkanRenderer& renderer, ui::Font& font, std::string_view title,
               const std::vector<ProgressStep>& steps, std::string& error)
{
    int font_pixels = 0;
    for (size_t done = 0; done < steps.size(); ++done) {
        // Only a quit is taken, so the game still gets the window's other events
        SDL_PumpEvents();
        SDL_Event quit;
        if (SDL_PeepEvents(&quit, 1, SDL_GETEVENT, SDL_EVENT_QUIT, SDL_EVENT_QUIT) > 0) {
            error.clear();
            return false;
        }
        int width = 0, height = 0;
        SDL_GetWindowSizeInPixels(window, &width, &height);
        if (VkExtent2D drawn = renderer.window_size(); int(drawn.width) != width || int(drawn.height) != height) {
            renderer.request_resize();
        }
        const int wanted_pixels = std::max(18, int(renderer.window_size().height * 0.05f));
        if (wanted_pixels != font_pixels) {
            std::string font_error;
            if (!font.load(ui::kMenuFont, float(wanted_pixels), font_error) ||
                !renderer.overlay().set_font(font, font_error)) {
                SDL_Log("%.*s: %s", int(title.size()), title.data(), font_error.c_str());
            }
            font_pixels = wanted_pixels;
        }
        if (!(SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)) {
            draw(renderer, font, title, int(done * 100 / steps.size()));
            renderer.present();
        }
        if (!steps[done](error)) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool run_with_progress(SDL_Window* window, VulkanRenderer& renderer, std::string_view title,
                       const std::vector<ProgressStep>& steps, std::string& error)
{
    ui::Font font;
    const bool done = run_steps(window, renderer, font, title, steps, error);
    renderer.overlay().forget_font();
    return done;
}
