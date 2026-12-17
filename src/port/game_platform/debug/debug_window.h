#pragma once
// The debug window (F3), over the game's frame, with where a frame's time goes and where the game is
class VulkanRenderer;
namespace ui {
class Font;
}

namespace debug_window {

// The processor's time for the parts of a frame the game loop does itself
struct FrameTimes {
    double frame_ms;    // since the frame before started
    double game_ms;     // the game's and the sound's, in a frame with a new game frame
    double showing_ms;  // handing the frame to the graphics card and the screen
    double waiting_ms;  // for the screen's next refresh
    bool game_frame;
};

// Steps from nothing to the line, to the whole window, and back to nothing
void toggle();
bool shown();
// Into the averages the window shows, renewed twice a second
void note_frame(const FrameTimes& times);
// Also writes the averages into the log every 5 seconds, window or not
void log_speed(bool on);
// Puts the window into the overlay, which the next frame shows
void draw(VulkanRenderer& renderer);

// At a size for the window's height, put on the overlay; null when it can't load
const ui::Font* font(VulkanRenderer& renderer);

}  // namespace debug_window
