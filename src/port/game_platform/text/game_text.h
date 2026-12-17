#pragma once
// Text in sharp letters (BIZ UDPGothic) as part of the game's frame. Each line is one packet in the ordering table,
// so it fades, overlaps and narrows for widescreen with the rest of the 2D.
#include <cstdint>
#include <string_view>

class GameRenderer;

namespace game_text {

enum Weight { kRegular, kBold };

struct Style {
    float size = 9;            // the font's size in PS1 pixels
    uint32_t color = 0xFFFFFF;  // red in the low byte
    Weight weight = kRegular;
    float thicker = 0;         // how much thicker the strokes are, in parts of the size
    uint32_t border_color = 0;
    float border = 0;          // the width of a border around the letters, in parts of the size; 0 for none
    float squeeze = 1;         // how much narrower the letters are (1 for not at all)
};

// Loads the fonts and hands the renderer their letters; false when they can't be read, and then no text is drawn
bool connect(GameRenderer& renderer);
bool ready();
// How wide a line is, in PS1 pixels
float width(std::u16string_view text, const Style& style);
// How tall its capitals are, in PS1 pixels
float cap_height(const Style& style);
// How far a line reaches above and below its baseline, in PS1 pixels
void reach(std::u16string_view text, const Style& style, float& above, float& below);
// How far a character's outline reaches to the left and right of the pen, in PS1 pixels; false without it
bool reach_across(char16_t character, const Style& style, float& left, float& right);
// How far a character's outline reaches above and below its baseline (negative for a dash), in PS1 pixels
bool reach_up_and_down(char16_t character, const Style& style, float& above, float& below);

// The images of keys, buttons and the mouse, from Kenney's Input Prompts fonts
enum class IconFont { kXbox, kPlayStation, kSwitch, kKeyboardMouse };
// The character a line draws the image with, where `glyph` is the image's character in its font's list
char16_t icon(IconFont font, char16_t glyph);
// Whether the images' fonts could be read
bool has_icons();
// Adds a line at an ordering table place, its baseline starting at (x, y) in PS1 pixels
void add_line(uint32_t* table_place, float x, float y, std::u16string_view text, const Style& style);

}  // namespace game_text
