#include "game_platform/screens/list_menu.h"

#include "game_platform/debug/debug_window.h"
#include "renderer/vulkan_renderer.h"
#include "ui/font.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <vector>

namespace list_menu {
namespace {

SDL_Cursor* g_hand = nullptr;
SDL_Cursor* g_arrow = nullptr;

void point(bool on_row)
{
    if (!g_hand) {
        g_hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_POINTER);
        g_arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
    }
    SDL_SetCursor(on_row ? g_hand : g_arrow);
}

// The mouse's places come in the window's points, the list is drawn in its pixels
float pixels_per_point(SDL_WindowID id)
{
    SDL_Window* window = SDL_GetWindowFromID(id);
    const float density = window ? SDL_GetWindowPixelDensity(window) : 1.0f;
    return density > 0 ? density : 1.0f;
}

}  // namespace

int ListMenu::row_at(float x, float y) const
{
    if (line_ <= 0 || x < left_ || x >= right_ || y < top_) {
        return -1;
    }
    const int row = int((y - top_) / line_);
    return row < rows_ ? first_ + row : -1;
}

void ListMenu::show(int count)
{
    shown_ = std::max(shown_, 1);
    if (choice_ < first_) {
        first_ = choice_;
    } else if (choice_ >= first_ + shown_) {
        first_ = choice_ - shown_ + 1;
    }
    first_ = std::clamp(first_, 0, std::max(count - shown_, 0));
}

void ListMenu::set_choice(int choice, int count)
{
    choice_ = std::clamp(choice, 0, std::max(count - 1, 0));
    show(count);
}

ListMenu::Action ListMenu::handle(const SDL_Event& event, int count)
{
    switch (event.type) {
    case SDL_EVENT_KEY_DOWN: {
        const SDL_Keycode key = event.key.key;
        if (count <= 0 || (key != SDLK_UP && key != SDLK_DOWN && key != SDLK_PAGEUP && key != SDLK_PAGEDOWN)) {
            return Action::kNone;
        }
        set_choice(key == SDLK_UP         ? (choice_ + count - 1) % count
                   : key == SDLK_DOWN     ? (choice_ + 1) % count
                   : key == SDLK_PAGEUP   ? choice_ - shown_
                                          : choice_ + shown_,
                   count);
        return Action::kTaken;
    }
    case SDL_EVENT_MOUSE_MOTION: {
        const float scale = pixels_per_point(event.motion.windowID);
        const int row = row_at(event.motion.x * scale, event.motion.y * scale);
        if (row >= 0 && row < count) {
            choice_ = row;
        }
        if ((row >= 0) != pointing_) {
            pointing_ = row >= 0;
            point(pointing_);
        }
        return Action::kTaken;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
        const float scale = pixels_per_point(event.button.windowID);
        const int row = row_at(event.button.x * scale, event.button.y * scale);
        if (row < 0 || row >= count) {
            return Action::kTaken;
        }
        choice_ = row;
        return event.button.button == SDL_BUTTON_LEFT    ? Action::kClicked
               : event.button.button == SDL_BUTTON_RIGHT ? Action::kRightClicked
                                                         : Action::kTaken;
    }
    case SDL_EVENT_MOUSE_WHEEL: {
        const float notches = event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -event.wheel.y : event.wheel.y;
        if (notches != 0 && count > 0) {
            first_ = std::clamp(first_ + (notches > 0 ? -3 : 3), 0, std::max(count - shown_, 0));
            choice_ = std::clamp(choice_, first_, std::min(first_ + shown_, count) - 1);
        }
        return Action::kTaken;
    }
    case SDL_EVENT_MOUSE_BUTTON_UP:
        return Action::kTaken;
    default:
        return Action::kNone;
    }
}

void ListMenu::close()
{
    if (pointing_) {
        pointing_ = false;
        point(false);
    }
}

bool MenuState::holds_game(std::span<const SDL_Scancode> keys)
{
    if (open) {
        return true;
    }
    if (!closing) {
        return false;
    }
    int count = 0;
    const bool* down = SDL_GetKeyboardState(&count);
    for (const SDL_Scancode key : keys) {
        if (key < count && down[key]) {
            return true;
        }
    }
    closing = false;
    return false;
}

void MenuState::close()
{
    open = false;
    closing = true;
    message.clear();
    list.close();
}

void MenuState::back(int row_count)
{
    category = -1;
    list.set_choice(top_choice, row_count);
    message.clear();
}

void MenuState::leave(ListMenu::Action action, const SDL_Event& event, SDL_Keycode open_key, int row_count)
{
    const bool pressed = event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat;
    const SDL_Keycode key = pressed ? event.key.key : SDLK_UNKNOWN;
    if ((action == ListMenu::Action::kRightClicked || key == SDLK_BACKSPACE || key == SDLK_ESCAPE) && category >= 0) {
        back(row_count);
    } else if (key == SDLK_ESCAPE || key == open_key) {
        close();
    }
}

void ListMenu::draw(VulkanRenderer& renderer, const std::string& title, const std::string& help, int count,
                    const std::function<std::string(int)>& describe, const std::string& message)
{
    const ui::Font* font = debug_window::font(renderer);
    if (!font) {
        return;
    }
    Overlay& overlay = renderer.overlay();
    const VkExtent2D window = renderer.window_size();
    const float line = font->line_height(), padding = line * 0.6f;
    // As many rows as fit in about half the window
    shown_ = std::max(1, std::min(count, std::max(4, int(float(window.height) * 0.5f / line))));
    show(count);
    std::vector<std::string> lines = {title, help};
    for (int i = first_; i < first_ + shown_ && i < count; ++i) {
        lines.push_back(describe(i));
    }
    rows_ = int(lines.size()) - 2;
    if (!message.empty()) {
        lines.push_back(message);
    }
    float width = 0;
    for (const std::string& text : lines) {
        width = std::max(width, font->measure(text));
    }
    const float left = (float(window.width) - width) / 2 - padding;
    const float top = (float(window.height) - float(lines.size()) * line) / 2 - padding;
    overlay.add_rounded_rectangle(left, top, left + width + 2 * padding, top + float(lines.size()) * line + 2 * padding,
                                  line * 0.3f, {0, 0, 0, 200}, {0, 0, 0, 200});
    left_ = left;
    right_ = left + width + 2 * padding;
    top_ = top + padding + 2 * line;
    line_ = line;
    float baseline = top + padding + font->ascent();
    for (size_t i = 0; i < lines.size(); ++i) {
        const bool is_row = i >= 2 && int(i) < 2 + rows_;
        const bool chosen = is_row && first_ + int(i) - 2 == choice_;
        const bool hint = i == 1 || (!is_row && i >= 2);
        const OverlayColor color = chosen ? OverlayColor{255, 220, 90, 255}
                                   : hint ? OverlayColor{175, 190, 210, 255}
                                          : OverlayColor{240, 242, 248, 255};
        overlay.add_text(left + padding, baseline, lines[i], color);
        baseline += line;
    }
}

}  // namespace list_menu
