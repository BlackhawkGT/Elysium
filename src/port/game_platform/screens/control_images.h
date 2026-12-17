#pragma once
// The images of keys, mouse buttons and gamepad controls, from Kenney's Input Prompts fonts
#include <cstdint>
#include <string>

#include "game_platform/text/game_text.h"
#include "input/controller.h"

namespace control_images {

// An image from the fonts, or words where there is none
struct Label {
    std::u16string text;
    bool image = false;
    uint32_t color = 0;  // the button's own color on the controller (red in the low byte), 0 for none
    // The image's filled shape, drawn under it in kFillColor so that its inside isn't see-through; empty for none
    std::u16string fill;
};
// The dark gray inside the game's own button symbols
constexpr uint32_t kFillColor = 0x524141;

std::u16string words(const char* text);
// An image, by its character in its font's list; words without the fonts or without an image
Label image(game_text::IconFont font, char16_t glyph, const char* fallback);
// A gamepad control as the controller names it; `type` is the controller's SDL_GamepadType
Label gamepad_label(const input::Control& control, int type);
// A key by its keycap, a mouse button by its image
Label keyboard_label(const input::Control& control);
// The stick that moves (or turns and looks)
Label stick_label(bool right, int type);
// What the player presses for a PS1 button in menus and message boxes, on the keyboard or gamepad last used
Label pad_button(input::Action button);
// The same while playing, giving the player's own control (Jump for Cross) so prompts name the controls that play
Label player_button(input::Action button);

}  // namespace control_images
