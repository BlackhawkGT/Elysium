#pragma once
// Screens drawn from the game's state, in place of the game's drawing, through a mark linked into the frame's
// list
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "game_platform/drawing/game_display.h"

namespace ui_screens {

// A mark's low 16 bits hold the screen, then its part
enum Screen : uint8_t { kTitle = 1, kSubScreen, kMessageBoxes, kList, kWeaponDevelopment, kHud, kScreenEffects };

// Draws the screen at its mark, for each frame
void draw(const uint32_t* mark, uint32_t length);
// The mark in words, for the drawing report
std::string describe(const uint32_t* mark, uint32_t length);
// The buttons the mouse presses in the game's next frame, as the game reads its controller
uint16_t buttons();

// Links a mark carrying `size` bytes of the game's state into a layer of the frame being built
void link_mark(int layer, Screen screen, int part, const void* state, size_t size);

// The image the game's DrawItemIcon or DrawShopItemIcon picks for an item, as texture coordinates and palette, or 0
// for none. The game's function draws into the free room after the frame's packets, and the frame is left as it was.
uint32_t item_icon(int item);
uint32_t shop_item_icon(int item);

// The rating bars as DrawRatingBars and WeaponDevelopmentMenu_DrawWeaponStats draw them
constexpr int kBarFull = 56;
enum class MaxLabel : uint8_t { kNone, kMax, kUnlimited };
int bar_length(int level, int max_level);
int grown_length(int length, int before, int growth);
MaxLabel max_label(int stat, int level, int max_level, bool unlimited_energy);
void draw_rating_bar(float x, float y, float length, int u, int v);
void draw_max_label(float x, float y, MaxLabel label, int u, int v);

// Copies a drawing command's state out of its words; false when the command is too short
template <class State>
bool read_state(State& state, const uint32_t* words, size_t count)
{
    if (count * 4 < sizeof(State)) {
        return false;
    }
    std::memcpy(static_cast<void*>(&state), words, sizeof(State));
    return true;
}

inline uint32_t scaled(uint32_t color, float factor)
{
    uint32_t out = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        out |= uint32_t(std::lround(float((color >> shift) & 0xFF) * factor)) << shift;
    }
    return out;
}

inline float between(float before, float now, float progress)
{
    return before + (now - before) * progress;
}

// The game's frame counter in this frame. It counts one a game frame, around its 16 bits.
inline float counter_between(uint16_t now, float progress)
{
    return game_display::ui::frames_between() ? float(uint16_t(now - 1)) + progress : float(now);
}

// The hand cursor's sway, a step of `steps` every 2 game frames, going on between frames
float hand_sway(const int8_t (&steps)[16], uint16_t counter, float progress);

// A screen's state in the game frame drawn and in the game frame before, kept from the marks the frames meet
template <class State>
class FrameStates {
public:
    void take(const State& state)
    {
        const uint32_t frame = game_display::ui::frame();
        if (frame != frame_) {
            has_before_ = frame == frame_ + 1;
            before_ = now_;
            now_ = state;
            frame_ = frame;
        }
    }
    // Reads the state from a command's words and takes it; false when the command is too short
    bool take_words(const uint32_t* words, size_t count)
    {
        State state;
        if (!read_state(state, words, count)) {
            return false;
        }
        take(state);
        return true;
    }
    const State& now() const { return now_; }
    // The frame drawn's when the frame before didn't show the screen
    const State& before() const { return has_before_ ? before_ : now_; }
    // Whether the game frame the frames show has the screen
    bool shown() const { return frame_ == game_display::ui::frame(); }

private:
    State now_{}, before_{};
    uint32_t frame_ = 0;
    bool has_before_ = false;
};

}  // namespace ui_screens

namespace title_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
uint16_t buttons();
}  // namespace title_ui

namespace sub_screen_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
uint16_t buttons();
// An item's name in the game's text, and its image (texel, row and palette) at a place
const uint8_t* list_item_name(int item);
void list_icon(float x, float y, uint32_t icon);
}  // namespace sub_screen_ui

namespace list_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
}  // namespace list_ui

namespace weapon_development_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
}  // namespace weapon_development_ui

namespace hud_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
// The minimap's markers, and how far a packet between them moves in the frame
void minimap_marker(const uint32_t* packet, uint32_t length);
void minimap_slide(const uint32_t* packet, float& x, float& y);
// Moves the screen edges `left` and `right` of the minimap's window (drawing area x0 to x1) with it between frames
void minimap_window(int x0, int x1, float offset, float& left, float& right);
}  // namespace hud_ui

namespace screen_effects_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
}  // namespace screen_effects_ui

namespace message_box_ui {
void draw(int part, const uint32_t* state, size_t words);
std::string describe(int part, const uint32_t* state, size_t words);
void draw_bevel_box(float x, float y, float width, float height);
}  // namespace message_box_ui
