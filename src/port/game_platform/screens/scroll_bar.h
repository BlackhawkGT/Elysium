#pragma once
// The game's list scroll bar (DrawScrollBar), for the lists that had none
#include <cstdint>
#include <functional>

namespace scroll_bar {

using AddBox = std::function<void(int x, int y, int width, int height, uint32_t color)>;

// Marks the thumb's boxes, with how much lower it lay in the frame before, so it slides between frames
using AddMarker = std::function<void(bool begins, int lower)>;

// The ends, the track and a thumb showing which `shown` of `rows` rows are in view from `first_shown`, in
// thirds of a row. `arrow` lights the end the list moved toward (top below 0), `moved` is its move.
void draw(const AddBox& add_box, int x, int top, int height, int rows, int shown, int first_shown, int arrow,
          int moved = 0, const AddMarker& add_marker = {});

// The same drawn at every frame, with the thumb where `first_shown` rows, a fraction too, are scrolled past
using AddExactBox = std::function<void(float x, float y, float width, float height, uint32_t color)>;
void draw_exact(const AddExactBox& add_box, int x, int top, int height, int rows, int shown, float first_shown,
                int arrow);

}  // namespace scroll_bar
