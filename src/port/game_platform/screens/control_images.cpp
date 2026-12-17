#include "game_platform/screens/control_images.h"

#include "game_platform/game_input.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <iterator>
#include <utility>

namespace control_images {

using input::Control;

std::u16string words(const char* text)
{
    std::u16string out;
    for (; text && *text; ++text) {
        out += char16_t(uint8_t(*text));
    }
    return out;
}

// Each outline image of a font and its filled shape, by their characters in the font's list
struct Filled {
    char16_t outline, filled;
};
constexpr Filled kXboxFilled[] = {
    {0xE005, 0xE004}, {0xE007, 0xE006}, {0xE00A, 0xE009}, {0xE00B, 0xE008}, {0xE00D, 0xE00C}, {0xE00F, 0xE00E},
    {0xE011, 0xE010}, {0xE013, 0xE012}, {0xE015, 0xE014}, {0xE017, 0xE016}, {0xE01A, 0xE019}, {0xE01B, 0xE018},
    {0xE01D, 0xE01C}, {0xE01F, 0xE01E}, {0xE021, 0xE020}, {0xE025, 0xE024}, {0xE027, 0xE026}, {0xE029, 0xE028},
    {0xE02C, 0xE02B}, {0xE036, 0xE035}, {0xE038, 0xE037}, {0xE03A, 0xE039}, {0xE03C, 0xE03B}, {0xE03E, 0xE03D},
    {0xE040, 0xE03F}, {0xE042, 0xE041}, {0xE044, 0xE043}, {0xE046, 0xE045}, {0xE048, 0xE047}, {0xE04A, 0xE049},
    {0xE04C, 0xE04B}, {0xE04E, 0xE04D},
};
constexpr Filled kPlayStationFilled[] = {
    {0xE006, 0xE005}, {0xE008, 0xE007}, {0xE00A, 0xE009}, {0xE00C, 0xE00B}, {0xE00F, 0xE00E}, {0xE010, 0xE00D},
    {0xE01D, 0xE01C}, {0xE020, 0xE01F}, {0xE021, 0xE01E}, {0xE023, 0xE022}, {0xE026, 0xE025}, {0xE027, 0xE024},
    {0xE029, 0xE028}, {0xE02B, 0xE02A}, {0xE02D, 0xE02C}, {0xE02F, 0xE02E}, {0xE031, 0xE030}, {0xE03E, 0xE03D},
    {0xE040, 0xE03F}, {0xE042, 0xE041}, {0xE044, 0xE043}, {0xE046, 0xE045}, {0xE048, 0xE047}, {0xE04A, 0xE049},
    {0xE04C, 0xE04B}, {0xE04E, 0xE04D}, {0xE050, 0xE04F}, {0xE052, 0xE051}, {0xE054, 0xE053}, {0xE058, 0xE057},
    {0xE05A, 0xE059}, {0xE05C, 0xE05B}, {0xE05F, 0xE05E}, {0xE061, 0xE060}, {0xE063, 0xE062}, {0xE07A, 0xE079},
    {0xE07B, 0xE078}, {0xE07E, 0xE07D}, {0xE07F, 0xE07C}, {0xE082, 0xE081}, {0xE083, 0xE080}, {0xE086, 0xE085},
    {0xE087, 0xE084},
};
constexpr Filled kSwitchFilled[] = {
    {0xE005, 0xE004}, {0xE007, 0xE006}, {0xE009, 0xE008}, {0xE00B, 0xE00A}, {0xE00D, 0xE00C}, {0xE00F, 0xE00E},
    {0xE011, 0xE010}, {0xE013, 0xE012}, {0xE015, 0xE014}, {0xE017, 0xE016}, {0xE019, 0xE018}, {0xE01B, 0xE01A},
    {0xE01D, 0xE01C}, {0xE01F, 0xE01E}, {0xE023, 0xE022}, {0xE025, 0xE024}, {0xE027, 0xE026}, {0xE02A, 0xE029},
    {0xE02C, 0xE02B}, {0xE02E, 0xE02D}, {0xE030, 0xE02F}, {0xE034, 0xE033}, {0xE036, 0xE035}, {0xE038, 0xE037},
    {0xE03B, 0xE03A}, {0xE03D, 0xE03C}, {0xE03F, 0xE03E}, {0xE043, 0xE042}, {0xE045, 0xE044}, {0xE046, 0xE041},
    {0xE048, 0xE047}, {0xE04A, 0xE049}, {0xE04B, 0xE040}, {0xE04E, 0xE04D}, {0xE050, 0xE04F}, {0xE051, 0xE04C},
    {0xE053, 0xE052}, {0xE055, 0xE054}, {0xE057, 0xE056}, {0xE059, 0xE058}, {0xE06F, 0xE06E},
};
constexpr Filled kKeyboardMouseFilled[] = {
    {0xE002, 0xE001}, {0xE004, 0xE003}, {0xE006, 0xE005}, {0xE008, 0xE007}, {0xE00A, 0xE009}, {0xE00C, 0xE00B},
    {0xE00E, 0xE00D}, {0xE010, 0xE00F}, {0xE012, 0xE011}, {0xE014, 0xE013}, {0xE016, 0xE015}, {0xE018, 0xE017},
    {0xE01A, 0xE019}, {0xE01C, 0xE01B}, {0xE01E, 0xE01D}, {0xE020, 0xE01F}, {0xE022, 0xE021}, {0xE024, 0xE023},
    {0xE028, 0xE027}, {0xE02A, 0xE029}, {0xE02C, 0xE02B}, {0xE02F, 0xE02E}, {0xE031, 0xE030}, {0xE033, 0xE032},
    {0xE035, 0xE034}, {0xE037, 0xE036}, {0xE03B, 0xE03A}, {0xE03C, 0xE039}, {0xE03D, 0xE038}, {0xE03F, 0xE03E},
    {0xE041, 0xE040}, {0xE043, 0xE042}, {0xE045, 0xE044}, {0xE047, 0xE046}, {0xE04A, 0xE049}, {0xE04B, 0xE048},
    {0xE04D, 0xE04C}, {0xE04F, 0xE04E}, {0xE051, 0xE050}, {0xE053, 0xE052}, {0xE055, 0xE054}, {0xE057, 0xE056},
    {0xE059, 0xE058}, {0xE05B, 0xE05A}, {0xE05D, 0xE05C}, {0xE05F, 0xE05E}, {0xE061, 0xE060}, {0xE063, 0xE062},
    {0xE065, 0xE064}, {0xE069, 0xE068}, {0xE06B, 0xE06A}, {0xE06D, 0xE06C}, {0xE06E, 0xE067}, {0xE070, 0xE06F},
    {0xE072, 0xE071}, {0xE074, 0xE073}, {0xE076, 0xE075}, {0xE078, 0xE077}, {0xE07A, 0xE079}, {0xE07C, 0xE07B},
    {0xE07E, 0xE07D}, {0xE07F, 0xE066}, {0xE081, 0xE080}, {0xE083, 0xE082}, {0xE085, 0xE084}, {0xE087, 0xE086},
    {0xE089, 0xE088}, {0xE08B, 0xE08A}, {0xE08D, 0xE08C}, {0xE08F, 0xE08E}, {0xE091, 0xE090}, {0xE093, 0xE092},
    {0xE095, 0xE094}, {0xE097, 0xE096}, {0xE099, 0xE098}, {0xE09B, 0xE09A}, {0xE09D, 0xE09C}, {0xE09F, 0xE09E},
    {0xE0A1, 0xE0A0}, {0xE0A2, 0xE000}, {0xE0A4, 0xE0A3}, {0xE0A6, 0xE0A5}, {0xE0A8, 0xE0A7}, {0xE0AB, 0xE0AA},
    {0xE0AC, 0xE0A9}, {0xE0AE, 0xE0AD}, {0xE0B0, 0xE0AF}, {0xE0B2, 0xE0B1}, {0xE0B4, 0xE0B3}, {0xE0B6, 0xE0B5},
    {0xE0B8, 0xE0B7}, {0xE0BA, 0xE0B9}, {0xE0BC, 0xE0BB}, {0xE0BE, 0xE0BD}, {0xE0C0, 0xE0BF}, {0xE0C2, 0xE0C1},
    {0xE0C5, 0xE0C4}, {0xE0C6, 0xE0C3}, {0xE0C8, 0xE0C7}, {0xE0CA, 0xE0C9}, {0xE0CD, 0xE0CC}, {0xE0CE, 0xE0CB},
    {0xE0D0, 0xE0CF}, {0xE0D4, 0xE0D3}, {0xE0D5, 0xE0D2}, {0xE0D6, 0xE0D1}, {0xE0D8, 0xE0D7}, {0xE0DA, 0xE0D9},
    {0xE0DC, 0xE0DB}, {0xE0DE, 0xE0DD}, {0xE0E0, 0xE0DF}, {0xE0E2, 0xE0E1}, {0xE0E4, 0xE0E3}, {0xE0E6, 0xE0E5},
    {0xE0E8, 0xE0E7}, {0xE0EC, 0xE0EB}, {0xE0EE, 0xE0E9}, {0xE0F0, 0xE0EF}, {0xE0F3, 0xE0F2}, {0xE0F4, 0xE0F1},
    {0xE0F6, 0xE0F5}, {0xE0F8, 0xE0F7}, {0xE0FB, 0xE0FA}, {0xE0FD, 0xE0FC}, {0xE0FE, 0xE0F9},
};

Label image(game_text::IconFont font, char16_t glyph, const char* fallback)
{
    if (glyph == 0 || !game_text::has_icons()) {
        return {words(fallback), false};
    }
    Label label{std::u16string(1, game_text::icon(font, glyph)), true};
    static const std::pair<const Filled*, const Filled*> kFilled[] = {
        {std::begin(kXboxFilled), std::end(kXboxFilled)},
        {std::begin(kPlayStationFilled), std::end(kPlayStationFilled)},
        {std::begin(kSwitchFilled), std::end(kSwitchFilled)},
        {std::begin(kKeyboardMouseFilled), std::end(kKeyboardMouseFilled)},
    };
    const auto [first, last] = kFilled[size_t(font)];
    const Filled* const found =
        std::lower_bound(first, last, glyph, [](const Filled& each, char16_t g) { return each.outline < g; });
    if (found != last && found->outline == glyph) {
        label.fill = std::u16string(1, game_text::icon(font, found->filled));
    }
    return label;
}

enum class Maker { kXbox, kPlayStation5, kPlayStation4, kPlayStation3, kNintendo };

Maker maker_of(int type)
{
    switch (SDL_GamepadType(type)) {
    case SDL_GAMEPAD_TYPE_PS3:
        return Maker::kPlayStation3;
    case SDL_GAMEPAD_TYPE_PS4:
        return Maker::kPlayStation4;
    case SDL_GAMEPAD_TYPE_PS5:
        return Maker::kPlayStation5;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        return Maker::kNintendo;
    default:
        return Maker::kXbox;  // Xbox controllers and the many made like them
    }
}

// The same control's image on an Xbox, PlayStation and Switch controller, by the connected controller's maker
Label pad_image(int type, char16_t on_xbox, char16_t on_playstation, char16_t on_switch, const char* fallback)
{
    switch (maker_of(type)) {
    case Maker::kXbox:
        return image(game_text::IconFont::kXbox, on_xbox, fallback);
    case Maker::kNintendo:
        return image(game_text::IconFont::kSwitch, on_switch, fallback);
    default:
        return image(game_text::IconFont::kPlayStation, on_playstation, fallback);
    }
}

Label stick_label(bool right, int type)
{
    return right ? pad_image(type, 0xE057, 0xE06C, 0xE062, "Right stick")
                 : pad_image(type, 0xE04F, 0xE064, 0xE05A, "Left stick");
}

// A controller's control as it names it, the face buttons by their labels and the others by the maker's names
Label gamepad_label(const Control& control, int type)
{
    const Maker maker = maker_of(type);
    const bool ps5 = maker == Maker::kPlayStation5, ps4 = maker == Maker::kPlayStation4;
    if (control.kind == Control::Kind::GamepadButton) {
        const auto button = SDL_GamepadButton(control.code);
        switch (button) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_WEST:
        case SDL_GAMEPAD_BUTTON_NORTH: {
            const bool nintendo = maker == Maker::kNintendo;
            const game_text::IconFont font = nintendo ? game_text::IconFont::kSwitch : game_text::IconFont::kXbox;
            switch (SDL_GetGamepadButtonLabelForType(SDL_GamepadType(type), button)) {
            case SDL_GAMEPAD_BUTTON_LABEL_A:
                return image(font, 0xE005, "A");
            case SDL_GAMEPAD_BUTTON_LABEL_B:
                return image(font, 0xE007, "B");
            case SDL_GAMEPAD_BUTTON_LABEL_X:
                return image(font, nintendo ? 0xE019 : 0xE01F, "X");
            case SDL_GAMEPAD_BUTTON_LABEL_Y:
                return image(font, nintendo ? 0xE01B : 0xE021, "Y");
            case SDL_GAMEPAD_BUTTON_LABEL_CROSS:
                return image(game_text::IconFont::kPlayStation, 0xE04C, "Cross");
            case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:
                return image(game_text::IconFont::kPlayStation, 0xE042, "Circle");
            case SDL_GAMEPAD_BUTTON_LABEL_SQUARE:
                return image(game_text::IconFont::kPlayStation, 0xE052, "Square");
            case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:
                return image(game_text::IconFont::kPlayStation, 0xE054, "Triangle");
            default:
                break;
            }
            break;
        }
        case SDL_GAMEPAD_BUTTON_BACK:
            return pad_image(type, 0xE01D, ps5 ? 0xE021 : ps4 ? 0xE00C : 0xE006, 0xE00D, "Back");
        case SDL_GAMEPAD_BUTTON_GUIDE:
            return pad_image(type, 0xE042, 0, 0xE009, "Home");
        case SDL_GAMEPAD_BUTTON_START:
            return pad_image(type, 0xE015, ps5 ? 0xE027 : ps4 ? 0xE00A : 0xE008, 0xE00F, "Start");
        case SDL_GAMEPAD_BUTTON_LEFT_STICK:
            return pad_image(type, 0xE053, 0xE068, 0xE05E, "L3");
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK:
            return pad_image(type, 0xE05B, 0xE070, 0xE066, "R3");
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
            return pad_image(type, 0xE044, 0xE07B, 0xE00B, "L1");
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
            return pad_image(type, 0xE04A, 0xE083, 0xE011, "R1");
        case SDL_GAMEPAD_BUTTON_DPAD_UP:
            return pad_image(type, 0xE036, 0xE061, 0xE03D, "Up");
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
            return pad_image(type, 0xE025, 0xE058, 0xE034, "Down");
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
            return pad_image(type, 0xE029, 0xE05C, 0xE038, "Left");
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
            return pad_image(type, 0xE02C, 0xE05F, 0xE03B, "Right");
        case SDL_GAMEPAD_BUTTON_MISC1:
            return pad_image(type, 0xE017, 0, 0, "Share");
        case SDL_GAMEPAD_BUTTON_TOUCHPAD:
            return pad_image(type, 0, ps5 ? 0xE031 : ps4 ? 0xE010 : 0, 0, "Touchpad");
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1:
            return pad_image(type, 0xE040, 0, 0, "P1");
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1:
            return pad_image(type, 0xE03E, 0, 0, "P3");
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2:
            return pad_image(type, 0xE03C, 0, 0, "P2");
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2:
            return pad_image(type, 0xE03A, 0, 0, "P4");
        default:
            break;
        }
        const char* name = SDL_GetGamepadStringForButton(button);
        return {words(name ? name : "?"), false};
    }
    const bool positive = control.kind == Control::Kind::GamepadAxisPositive;
    switch (SDL_GamepadAxis(control.code)) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER:
        return pad_image(type, 0xE048, 0xE07F, 0xE01D, "L2");
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER:
        return pad_image(type, 0xE04E, 0xE087, 0xE01F, "R2");
    case SDL_GAMEPAD_AXIS_LEFTX:
        return positive ? pad_image(type, 0xE054, 0xE069, 0xE05F, "Left stick right")
                        : pad_image(type, 0xE052, 0xE067, 0xE05D, "Left stick left");
    case SDL_GAMEPAD_AXIS_LEFTY:
        return positive ? pad_image(type, 0xE050, 0xE065, 0xE05B, "Left stick down")
                        : pad_image(type, 0xE055, 0xE06A, 0xE060, "Left stick up");
    case SDL_GAMEPAD_AXIS_RIGHTX:
        return positive ? pad_image(type, 0xE05C, 0xE071, 0xE067, "Right stick right")
                        : pad_image(type, 0xE05A, 0xE06F, 0xE065, "Right stick left");
    case SDL_GAMEPAD_AXIS_RIGHTY:
        return positive ? pad_image(type, 0xE058, 0xE06D, 0xE063, "Right stick down")
                        : pad_image(type, 0xE05D, 0xE072, 0xE068, "Right stick up");
    default:
        return {};
    }
}

// The keys that have a keycap in the keyboard's font
struct KeyImage {
    SDL_Scancode key;
    char16_t glyph;
};
constexpr KeyImage kKeyImages[] = {
    {SDL_SCANCODE_A, 0xE016}, {SDL_SCANCODE_B, 0xE037}, {SDL_SCANCODE_C, 0xE047}, {SDL_SCANCODE_D, 0xE057},
    {SDL_SCANCODE_E, 0xE05B}, {SDL_SCANCODE_F, 0xE07F}, {SDL_SCANCODE_G, 0xE083}, {SDL_SCANCODE_H, 0xE085},
    {SDL_SCANCODE_I, 0xE089}, {SDL_SCANCODE_J, 0xE08D}, {SDL_SCANCODE_K, 0xE08F}, {SDL_SCANCODE_L, 0xE091},
    {SDL_SCANCODE_M, 0xE093}, {SDL_SCANCODE_N, 0xE097}, {SDL_SCANCODE_O, 0xE09F}, {SDL_SCANCODE_P, 0xE0A4},
    {SDL_SCANCODE_Q, 0xE0B4}, {SDL_SCANCODE_R, 0xE0BA}, {SDL_SCANCODE_S, 0xE0BE}, {SDL_SCANCODE_T, 0xE0D0},
    {SDL_SCANCODE_U, 0xE0DA}, {SDL_SCANCODE_V, 0xE0DE}, {SDL_SCANCODE_W, 0xE0E0}, {SDL_SCANCODE_X, 0xE0E4},
    {SDL_SCANCODE_Y, 0xE0E6}, {SDL_SCANCODE_Z, 0xE0E8}, {SDL_SCANCODE_1, 0xE004}, {SDL_SCANCODE_2, 0xE006},
    {SDL_SCANCODE_3, 0xE008}, {SDL_SCANCODE_4, 0xE00A}, {SDL_SCANCODE_5, 0xE00C}, {SDL_SCANCODE_6, 0xE00E},
    {SDL_SCANCODE_7, 0xE010}, {SDL_SCANCODE_8, 0xE012}, {SDL_SCANCODE_9, 0xE014}, {SDL_SCANCODE_0, 0xE002},
    {SDL_SCANCODE_RETURN, 0xE05F}, {SDL_SCANCODE_ESCAPE, 0xE063}, {SDL_SCANCODE_BACKSPACE, 0xE03D},
    {SDL_SCANCODE_TAB, 0xE0D6}, {SDL_SCANCODE_SPACE, 0xE0CE}, {SDL_SCANCODE_MINUS, 0xE095},
    {SDL_SCANCODE_EQUALS, 0xE061}, {SDL_SCANCODE_LEFTBRACKET, 0xE045}, {SDL_SCANCODE_RIGHTBRACKET, 0xE03F},
    {SDL_SCANCODE_BACKSLASH, 0xE0C8}, {SDL_SCANCODE_SEMICOLON, 0xE0C2}, {SDL_SCANCODE_APOSTROPHE, 0xE01C},
    {SDL_SCANCODE_GRAVE, 0xE0D8}, {SDL_SCANCODE_COMMA, 0xE051}, {SDL_SCANCODE_PERIOD, 0xE0AE},
    {SDL_SCANCODE_SLASH, 0xE0CA}, {SDL_SCANCODE_CAPSLOCK, 0xE04B}, {SDL_SCANCODE_PRINTSCREEN, 0xE0B2},
    {SDL_SCANCODE_SCROLLLOCK, 0xE0C0}, {SDL_SCANCODE_PAUSE, 0xE0AC}, {SDL_SCANCODE_INSERT, 0xE08B},
    {SDL_SCANCODE_HOME, 0xE087}, {SDL_SCANCODE_PAGEUP, 0xE0A8}, {SDL_SCANCODE_DELETE, 0xE059},
    {SDL_SCANCODE_END, 0xE05D}, {SDL_SCANCODE_PAGEDOWN, 0xE0A6}, {SDL_SCANCODE_RIGHT, 0xE022},
    {SDL_SCANCODE_LEFT, 0xE020}, {SDL_SCANCODE_DOWN, 0xE01E}, {SDL_SCANCODE_UP, 0xE024},
    {SDL_SCANCODE_NUMLOCKCLEAR, 0xE099}, {SDL_SCANCODE_KP_MULTIPLY, 0xE035}, {SDL_SCANCODE_KP_PLUS, 0xE09D},
    {SDL_SCANCODE_KP_ENTER, 0xE09B}, {SDL_SCANCODE_LCTRL, 0xE055}, {SDL_SCANCODE_LSHIFT, 0xE0C6},
    {SDL_SCANCODE_LALT, 0xE018}, {SDL_SCANCODE_RCTRL, 0xE055}, {SDL_SCANCODE_RSHIFT, 0xE0C6},
    {SDL_SCANCODE_RALT, 0xE018},
};

// Keys without a keycap in the font go by name, the number pad's "Keypad 5" as "Num 5"
Label keyboard_label(const Control& control)
{
    if (control.kind == Control::Kind::Key) {
        for (const KeyImage& each : kKeyImages) {
            if (each.key == control.code && game_text::has_icons()) {
                return image(game_text::IconFont::kKeyboardMouse, each.glyph, nullptr);
            }
        }
        std::string name = SDL_GetScancodeName(SDL_Scancode(control.code));
        if (name.rfind("Keypad ", 0) == 0) {
            name = "Num " + name.substr(7);
        }
        return {words(name.c_str()), false};
    }
    if (control.kind == Control::Kind::MouseButton) {
        // Left, middle, right, back and forward
        constexpr char16_t kGlyphs[] = {0xE0EC, 0xE0F4, 0xE0F0, 0xE0FB, 0xE0FD};
        constexpr const char* kNames[] = {"Left click", "Middle click", "Right click", "Mouse 4", "Mouse 5"};
        const size_t b = size_t(std::clamp(control.code, 1, 5) - 1);
        return image(game_text::IconFont::kKeyboardMouse, kGlyphs[b], kNames[b]);
    }
    return {};
}


namespace {

// The face buttons' colors on the controllers that color them, red in the low byte
uint32_t face_color(int type, SDL_GamepadButtonLabel label)
{
    switch (label) {
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS:
        return 0xF0B47C;
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:
        return 0x7064F0;
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:
        return 0xB0D840;
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE:
        return 0xD09CE8;
    default:
        break;
    }
    if (maker_of(type) != Maker::kXbox) {
        return 0;
    }
    switch (label) {
    case SDL_GAMEPAD_BUTTON_LABEL_A:
        return 0x40C870;
    case SDL_GAMEPAD_BUTTON_LABEL_B:
        return 0x4848F0;
    case SDL_GAMEPAD_BUTTON_LABEL_X:
        return 0xF0A040;
    case SDL_GAMEPAD_BUTTON_LABEL_Y:
        return 0x40D0F0;
    default:
        return 0;
    }
}

Label control_label(const Control& control, input::Device device, int type)
{
    if (device == input::Device::Keyboard) {
        return keyboard_label(control);
    }
    Label label = gamepad_label(control, type);
    if (control.kind == input::Control::Kind::GamepadButton) {
        label.color = face_color(
            type, SDL_GetGamepadButtonLabelForType(SDL_GamepadType(type), SDL_GamepadButton(control.code)));
    }
    return label;
}

}  // namespace

Label pad_button(input::Action button)
{
    const input::Controller& controller = game_input::controller();
    const int type = controller.source().gamepad_type();
    const input::Device last = game_input::last_device();
    for (const input::Device device : {last, last == input::Device::Keyboard ? input::Device::Gamepad
                                                                              : input::Device::Keyboard}) {
        // Start has no key in the menus; the player's Pause control gives it where it matters
        if (device == input::Device::Keyboard && button == input::Action::Start) {
            const input::Control& pause = controller.control(input::PlayerAction::Pause, device);
            if (pause.kind != input::Control::Kind::None) {
                return keyboard_label(pause);
            }
        }
        for (const input::Control& control : controller.bindings(button)) {
            if (control.kind == input::Control::Kind::None || control.device() != device) {
                continue;
            }
            return control_label(control, device, type);
        }
    }
    return {};
}

Label player_button(input::Action button)
{
    input::PlayerAction action;
    if (!input::player_action_of(button, action)) {
        return pad_button(button);
    }
    const input::Controller& controller = game_input::controller();
    const int type = controller.source().gamepad_type();
    const input::Device last = game_input::last_device();
    for (const input::Device device : {last, last == input::Device::Keyboard ? input::Device::Gamepad
                                                                              : input::Device::Keyboard}) {
        const input::Control& control = controller.control(action, device);
        if (control.kind == input::Control::Kind::None) {
            continue;
        }
        return control_label(control, device, type);
    }
    return pad_button(button);
}

}  // namespace control_images
