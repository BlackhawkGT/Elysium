#pragma once
// The list the debug menus show over the game, in the debug window's font
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_scancode.h>

#include <functional>
#include <span>
#include <string>

union SDL_Event;
class VulkanRenderer;

namespace list_menu {

class ListMenu {
public:
    // kTaken means the choice moved or the list scrolled
    enum class Action { kNone, kTaken, kClicked, kRightClicked };
    Action handle(const SDL_Event& event, int count);
    int choice() const { return choice_; }
    void set_choice(int choice, int count);
    // The pointer goes back to the usual one
    void close();
    void draw(VulkanRenderer& renderer, const std::string& title, const std::string& help, int count,
              const std::function<std::string(int)>& describe, const std::string& message);

private:
    // The row at a place in the window's pixels, as last drawn; -1 for none
    int row_at(float x, float y) const;
    void show(int count);

    int choice_ = 0;
    int first_ = 0, shown_ = 1;  // the first row in view, and how many fit
    int rows_ = 0;               // how many were drawn last
    float left_ = 0, right_ = 0, top_ = 0, line_ = 0;
    bool pointing_ = false;
};

// What the spawn and warp menus keep the same way. The category is -1 for the list of categories.
struct MenuState {
    ListMenu list;
    bool open = false;
    bool closing = false;  // closed, while the keys that closed it may still be down
    int category = -1;
    int top_choice = 0;
    std::string message;

    void close();
    // Back to the list of categories, which has `row_count` rows
    void back(int row_count);
    // What both menus do with the keys and clicks the rest leaves over. A right click or Backspace goes back, and
    // Escape or `open_key`, which opened the menu, goes back or closes it.
    void leave(ListMenu::Action action, const SDL_Event& event, SDL_Keycode open_key, int row_count);
    // The game waits after a menu closes until `keys` are let go, since it reads the keyboard as it is
    bool holds_game(std::span<const SDL_Scancode> keys);
};

}  // namespace list_menu
