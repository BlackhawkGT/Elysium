#pragma once
// The launcher menu, shown when no game data is imported yet.
#include <filesystem>
#include <string>

class VulkanRenderer;
struct SDL_Window;

// The items and the choice, apart from the drawing so it can be tested without a screen.
class LauncherMenu {
public:
    enum class Item { SelectDiscImage, Quit };
    static constexpr int kItemCount = 2;
    static const char* item_text(int index);

    struct Box {
        float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    };

    // Places the items for a window size, given the height of the font's lines
    void lay_out(float window_width, float window_height, float line_height);
    Box item_box(int index) const;  // the area that answers the mouse
    float text_x() const { return text_x_; }
    float baseline(int index) const;
    // The item at a window position, or -1
    int item_at(float x, float y) const;

    int selected() const { return selected_; }
    // Moves the choice up (-1) or down (+1), wrapping around; true when it changed
    bool move(int step);
    // Chooses an item; true when it changed
    bool select(int index);

private:
    int selected_ = 0;
    float text_x_ = 0, first_baseline_ = 0, spacing_ = 0, line_height_ = 0, bar_width_ = 0;
};

enum class LauncherResult { DataReady, Quit };

// Runs the menu until the game data is there or the player quits. `notice` replaces the usual explanation.
LauncherResult run_launcher(SDL_Window* window, VulkanRenderer& renderer, const std::filesystem::path& data_root,
                            const std::string& notice = {});
