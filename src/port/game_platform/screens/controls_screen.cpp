#include "game_platform/screens/controls_screen.h"

#include "game_platform/screens/control_images.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/game_input.h"
#include "game_platform/game_prefix.h"
#include "game_platform/text/game_text.h"
#include "game_platform/screens/menu_look.h"
#include "game_platform/screens/menu_words.h"
#include "input/controller.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

extern "C" {
#include "controller.h"
#include "sound_names.h"
#include "game_functions.h"
#include "game_globals.h"
}

namespace {

using namespace menu_look;
using namespace control_images;
using input::Control;
using input::Device;
using input::PlayerAction;
using menu_words::in_text_language;

enum class Kind {
    kAction,      // a key or mouse button, and a gamepad control
    kMovement,    // the gamepad stick that moves
    kLook,        // the gamepad stick that turns and looks, and the mouse
    kMouseLook,   // the mouse turning and looking, on or off
    kMouseSpeed,
    kDefault,     // puts the default controls back
};

struct Row {
    std::u16string_view name;
    std::u16string_view help;
    Kind kind;
    PlayerAction action = PlayerAction::Forward;
};

const Row kRows[] = {
    {u"Move forward", u"Move forward.", Kind::kAction, PlayerAction::Forward},
    {u"Move backward", u"Move backward.", Kind::kAction, PlayerAction::Back},
    {u"Move left", u"Move to the left.", Kind::kAction, PlayerAction::MoveLeft},
    {u"Move right", u"Move to the right.", Kind::kAction, PlayerAction::MoveRight},
    {u"Turn left", u"Turn to the left.", Kind::kAction, PlayerAction::TurnLeft},
    {u"Turn right", u"Turn to the right.", Kind::kAction, PlayerAction::TurnRight},
    {u"Movement", u"Move with a stick.", Kind::kMovement},
    {u"Jump", u"Jump.", Kind::kAction, PlayerAction::Jump},
    {u"Shoot", u"Fire the buster.", Kind::kAction, PlayerAction::Buster},
    {u"Special weapon", u"Use the special weapon.", Kind::kAction, PlayerAction::SpecialWeapon},
    {u"Lock on", u"Lock on to a target.", Kind::kAction, PlayerAction::LockOn},
    {u"Interact", u"Talk, examine and open doors. Hold it to use the Jet Skates.", Kind::kAction, PlayerAction::Talk},
    {u"Aim mode", u"Stand still and aim freely.", Kind::kAction, PlayerAction::Look},
    {u"Look up", u"Look up.", Kind::kAction, PlayerAction::AimUp},
    {u"Look down", u"Look down.", Kind::kAction, PlayerAction::AimDown},
    {u"Look", u"Turn and look with a stick or the mouse.", Kind::kLook},
    {u"Center view", u"Level the view.", Kind::kAction, PlayerAction::LevelAim},
    {u"Pause", u"Pause the game.", Kind::kAction, PlayerAction::Pause},
    {u"Menu", u"Open the items, equipment and map.", Kind::kAction, PlayerAction::SubScreen},
    {u"Mouse look", u"Turn and look with the mouse.", Kind::kMouseLook},
    {u"Mouse sensitivity", u"Set how fast the mouse turns and looks.", Kind::kMouseSpeed},
    {u"Reset to defaults", u"Restore the default controls.", Kind::kDefault},
};
constexpr int kRowCount = int(std::size(kRows));

// In the frame's PS1 pixels; the sub-screen's button bar lies over the help window's bottom, as on the options page
constexpr int kWindowX = 16, kWindowY = 31, kWindowWidth = 288, kWindowHeight = 140;
constexpr int kHelpWindowY = 171, kHelpWindowHeight = 46;
constexpr int kHeaderY = 40;
constexpr int kTop = 58, kStep = 18, kRowsShown = 6;
// The rows show below the columns' names. Rows sliding past there or past the window's bottom are cut off.
constexpr int kListLeft = 16, kListTop = 57, kListWidth = 288, kListHeight = 110;
constexpr int kNameX = 30, kNameWidth = 100, kKeysX = 134, kPadX = 213, kCellWidth = 75;
constexpr int kRowRight = kPadX + kCellWidth;
constexpr int kBarLeft = 28, kBarRight = 280;
constexpr int kScrollX = 290, kScrollTop = 58, kScrollHeight = 106;
constexpr int kHelpX = 30, kHelpTop = 182, kHelpStep = 16, kHelpLines = 2, kHelpWidth = 262;
// The images' fonts draw them two thirds of their size tall, 13 of the box's 16 pixels
constexpr float kImageSize = 20.0f;
constexpr Uint64 kWaitLimit = 5000;  // milliseconds without a key or button before choosing one gives up

bool g_open = false;
MenuList g_list{kTop, kStep, kRowsShown, kScrollX, kScrollTop, kScrollHeight};
bool g_drawn = false;  // the rows were drawn in the frame before
int g_column = 0;      // 0 the keyboard's, 1 the controller's
bool g_waiting = false;
Uint64 g_waiting_since = 0;
std::vector<Control> g_held_at_start;  // held as the waiting began, each counting once it has been let go
int g_slide = 0;  // the game frames the cursor still slides after a move
bool g_clear_keys_held = false;
TypedHelp g_help;

Label cell_label(const Row& row, int column)
{
    const input::Controller& controller = game_input::controller();
    const int type = controller.source().gamepad_type();
    switch (row.kind) {
    case Kind::kAction: {
        const Control& control = controller.control(row.action, column == 0 ? Device::Keyboard : Device::Gamepad);
        if (control.kind == Control::Kind::None) {
            return {};
        }
        return column == 0 ? keyboard_label(control) : gamepad_label(control, type);
    }
    case Kind::kMovement:
        return column == 0 ? Label{} : stick_label(controller.moves_with_right_stick(), type);
    case Kind::kLook:
        if (column == 0) {
            return controller.mouse_aims() ? image(game_text::IconFont::kKeyboardMouse, 0xE0ED, "Mouse") : Label{};
        }
        return stick_label(!controller.moves_with_right_stick(), type);
    default:
        return {};
    }
}

// The rows with a cell for the keyboard and one for the controller; the others have one box
bool has_cells(const Row& row)
{
    return row.kind == Kind::kAction || row.kind == Kind::kMovement || row.kind == Kind::kLook;
}

// The keyboard has no stick to move with
bool changeable(const Row& row, int column)
{
    return !(row.kind == Kind::kMovement && column == 0);
}

std::u16string current_help()
{
    const Row& row = kRows[size_t(g_list.row)];
    if (g_waiting) {
        if (g_column == 1 && row.kind != Kind::kAction) {
            return std::u16string(in_text_language(u"Move the stick to use."));
        }
        return std::u16string(
            in_text_language(g_column == 0 ? u"Press the key or mouse button to use." : u"Press the button to use."));
    }
    if (row.kind == Kind::kAction) {
        return in_text_language(u"{} Press □ or Delete to clear it.", in_text_language(row.help));
    }
    return std::u16string(in_text_language(row.help));
}

void choose_row(int row, int way = 0)
{
    if (row == g_list.row) {
        return;
    }
    g_list.choose(row, way);
    PlayGameSound(SOUND_MENU_CURSOR);
}

void choose_column(int column)
{
    if (column != g_column) {
        g_column = column;
        PlayGameSound(SOUND_MENU_CURSOR);
    }
}

bool contains(const std::vector<Control>& controls, const Control& control)
{
    return std::find(controls.begin(), controls.end(), control) != controls.end();
}

void start_waiting()
{
    const input::InputSource& source = game_input::controller().source();
    g_held_at_start = input::held_controls(source, Device::Keyboard);
    const std::vector<Control> pads = input::held_controls(source, Device::Gamepad);
    g_held_at_start.insert(g_held_at_start.end(), pads.begin(), pads.end());
    g_waiting = true;
    g_waiting_since = SDL_GetTicks();
    game_input::set_waiting(true);
    PlayGameSound(SOUND_MENU_CONFIRM);
}

void stop_waiting(bool taken)
{
    g_waiting = false;
    game_input::set_waiting(false);
    PlayGameSound(taken ? SOUND_MENU_CONFIRM : SOUND_MENU_CANCEL);
}

// Which stick a stick direction belongs to
bool stick_of(const Control& control, bool& right)
{
    if (control.kind != Control::Kind::GamepadAxisPositive && control.kind != Control::Kind::GamepadAxisNegative) {
        return false;
    }
    switch (SDL_GamepadAxis(control.code)) {
    case SDL_GAMEPAD_AXIS_LEFTX:
    case SDL_GAMEPAD_AXIS_LEFTY:
        right = false;
        return true;
    case SDL_GAMEPAD_AXIS_RIGHTX:
    case SDL_GAMEPAD_AXIS_RIGHTY:
        right = true;
        return true;
    default:
        return false;
    }
}

// The chosen cell takes the first key or button of its own column pressed since the waiting began; one of the
// other column's gives up
void wait_for_control()
{
    input::Controller& controller = game_input::controller();
    std::vector<Control> keys = input::held_controls(controller.source(), Device::Keyboard);
    std::vector<Control> pads = input::held_controls(controller.source(), Device::Gamepad);
    std::erase_if(g_held_at_start, [&](const Control& c) { return !contains(keys, c) && !contains(pads, c); });
    const auto fresh = [](std::vector<Control>& held) {
        std::erase_if(held, [](const Control& c) { return contains(g_held_at_start, c); });
    };
    fresh(keys);
    fresh(pads);
    const Row& row = kRows[size_t(g_list.row)];
    if (g_column == 0 && !keys.empty()) {
        controller.set_control(row.action, Device::Keyboard, keys.front());
        game_input::controls_changed();
        stop_waiting(true);
        return;
    }
    if (g_column == 1 && !pads.empty()) {
        bool right = false;
        if (row.kind == Kind::kAction) {
            controller.set_control(row.action, Device::Gamepad, pads.front());
        } else if (stick_of(pads.front(), right)) {
            controller.set_moves_with_right_stick(row.kind == Kind::kMovement ? right : !right);
        } else {
            stop_waiting(false);
            return;
        }
        game_input::controls_changed();
        stop_waiting(true);
        return;
    }
    if (!(g_column == 0 ? pads : keys).empty() || SDL_GetTicks() - g_waiting_since > kWaitLimit) {
        stop_waiting(false);
    }
}

void switch_mouse_look()
{
    input::Controller& controller = game_input::controller();
    controller.set_mouse_aims(!controller.mouse_aims());
    game_input::controls_changed();
    PlayGameSound(SOUND_MENU_CONFIRM);
}

void act()
{
    const Row& row = kRows[size_t(g_list.row)];
    input::Controller& controller = game_input::controller();
    switch (row.kind) {
    case Kind::kAction:
        start_waiting();
        return;
    case Kind::kMovement:
        if (g_column == 1) {
            start_waiting();
        } else {
            PlayGameSound(SOUND_MENU_CANCEL);
        }
        return;
    case Kind::kLook:
        if (g_column == 1) {
            start_waiting();
        } else {
            switch_mouse_look();
        }
        return;
    case Kind::kMouseLook:
        switch_mouse_look();
        return;
    case Kind::kMouseSpeed:
        return;
    case Kind::kDefault:
        controller.use_default_controls();
        game_input::controls_changed();
        PlayGameSound(SOUND_MENU_CONFIRM);
        return;
    }
}

void clear_cell()
{
    const Row& row = kRows[size_t(g_list.row)];
    input::Controller& controller = game_input::controller();
    const Device device = g_column == 0 ? Device::Keyboard : Device::Gamepad;
    if (row.kind != Kind::kAction || controller.control(row.action, device).kind == Control::Kind::None) {
        return;
    }
    controller.set_control(row.action, device, Control{});
    game_input::controls_changed();
    PlayGameSound(SOUND_MENU_CANCEL);
}

void change_speed(int by)
{
    input::Controller& controller = game_input::controller();
    const int speed = std::clamp(controller.mouse_speed() + by, 1, 100);
    if (speed != controller.mouse_speed()) {
        controller.set_mouse_speed(speed);
        game_input::controls_changed();
        PlayGameSound(SOUND_MENU_CURSOR);
    }
}

// Where a row's boxes lie, its two cells or one box for the mouse's settings and for the defaults
bool box_at(const Row& row, float x, float y, int top, int& column)
{
    if (has_cells(row)) {
        for (int k = 0; k < 2; ++k) {
            if (inside(x, y, k == 0 ? kKeysX : kPadX, top, kCellWidth, kBoxHeight)) {
                column = k;
                return true;
            }
        }
        return false;
    }
    column = g_column;
    const int left = row.kind == Kind::kDefault ? kNameX : kKeysX;
    return inside(x, y, left, top, kRowRight - left, kBoxHeight);
}

// With the mouse, pointing chooses, a click acts, the wheel moves the cursor and a right click goes back
void use_pointer()
{
    const game_input::Pointer& pointer = game_input::pointer();
    if (pointer.wheel != 0) {
        choose_row(std::clamp(g_list.row - pointer.wheel, 0, kRowCount - 1));
    }
    if (pointer.back) {
        controls_screen::close();
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    if (!pointer.over || !inside(pointer.x, pointer.y, kListLeft, kListTop, kListWidth, kListHeight)) {
        return;
    }
    for (int r = g_list.first_in_view(); r < g_list.end_in_view(kRowCount); ++r) {
        const Row& row = kRows[size_t(r)];
        int column = 0;
        if (!box_at(row, pointer.x, pointer.y, g_list.y(r), column)) {
            continue;
        }
        if (changeable(row, column)) {
            game_input::want_hand();
        }
        if (pointer.moved || pointer.clicked) {
            choose_row(r);
            choose_column(column);
        }
        if (!pointer.clicked) {
            return;
        }
        if (row.kind != Kind::kMouseSpeed) {
            act();
        } else if (pointer.x < float(kKeysX + kArrowWidth)) {
            change_speed(-1);
        } else if (pointer.x >= float(kRowRight - kArrowWidth)) {
            change_speed(1);
        }
        return;
    }
}

// A box with a control's image or words in the middle; the chosen one pulses
void boxed_label(Group& boxes, int x, int y, int width, uint32_t box, const Label& label, uint32_t color, bool chosen)
{
    if (!label.image) {
        boxed_word(boxes, x, y, width, box, label.text, color, chosen);
        return;
    }
    boxes.box(x, y, width, kBoxHeight, chosen ? pulsed(kChosenDark, kChosenLight) : box);
    game_text::Style style;
    style.size = kImageSize;
    style.color = chosen ? pulsed(kChosenTextDark, kChosenTextLight) : color;
    float above = 0, below = 0;
    game_text::reach(label.text, style, above, below);
    const float left = float(x) + (float(width) - game_text::width(label.text, style)) / 2;
    const float baseline = float(y) + float(kBoxHeight) / 2 + (above - below) / 2;
    game_text::add_line(layer(3), left, baseline, label.text, style);
    // Linked after the image, so drawn under it
    style.color = control_images::kFillColor;
    game_text::add_line(layer(3), left, baseline, label.fill, style);
}

// The mouse's sensitivity between arrows, over both columns
void speed_box(Group& boxes, int y, bool chosen)
{
    const int speed = game_input::controller().mouse_speed();
    const std::string digits = std::to_string(speed);
    boxed_word(boxes, kKeysX, y, kRowRight - kKeysX, kLit, std::u16string(digits.begin(), digits.end()), kLitText,
               chosen);
    value_arrows(kKeysX, kRowRight, y, chosen, speed > 1, speed < 100);
}

}  // namespace

namespace controls_screen {

void open()
{
    g_open = true;
    g_list.reset();
    g_list.arrow = g_column = 0;
    g_drawn = g_waiting = false;
    g_slide = 0;
    g_help.clear();
}

void close()
{
    if (g_waiting) {
        g_waiting = false;
        game_input::set_waiting(false);
    }
    g_open = false;
}

bool is_open()
{
    return g_open;
}

void run()
{
    g_list.run();
    if (g_waiting) {
        wait_for_control();
        return;
    }
    const Row& row = kRows[size_t(g_list.row)];
    // The sensitivity keeps moving while held, as the options page's numbers do
    const bool number = row.kind == Kind::kMouseSpeed;
    auto [confirm, cancel, pressed, down, across] = menu_look::menu_pad(g_slide, number);
    if (down != 0) {
        choose_row((g_list.row + down + kRowCount) % kRowCount, down);
    } else if (across != 0 && number) {
        change_speed(across);
    } else if (across != 0 && row.kind == Kind::kMouseLook) {
        switch_mouse_look();
    } else if (across != 0 && has_cells(row)) {
        choose_column(across > 0 ? 1 : 0);
    }
    if (pressed & confirm) {
        act();
        return;
    }
    if (pressed & cancel) {
        close();
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    // Square clears the chosen cell, and so does Delete on the keyboard (Backspace goes back, as Escape does)
    const input::InputSource& source = game_input::controller().source();
    const bool clear_keys = source.key_down(SDL_SCANCODE_DELETE);
    if ((pressed & PAD_SQUARE) || (clear_keys && !g_clear_keys_held)) {
        clear_cell();
    }
    g_clear_keys_held = clear_keys;
    use_pointer();
}

void draw(SubScreenMenu* menu)
{
    const int slide = g_list.slide(g_drawn);
    g_drawn = true;
    DrawMenuWindow(menu, kWindowX, kWindowY, kWindowWidth, kWindowHeight, 2);
    DrawMenuWindow(menu, kWindowX, kHelpWindowY, kWindowWidth, kHelpWindowHeight, 0);

    Group shapes;
    options_title(shapes);
    g_list.draw_scroll_bar(shapes, kRowCount);
    boxed_word(shapes, kKeysX, kHeaderY, kCellWidth, kBox, in_text_language(u"Keyboard"), kBoxText);
    boxed_word(shapes, kPadX, kHeaderY, kCellWidth, kBox, in_text_language(u"Controller"), kBoxText);

    CutOffRows listed(kListLeft, kListTop, kListWidth, kListHeight, slide);
    const input::Controller& controller = game_input::controller();
    for (int r = g_list.first_in_view(); r < g_list.end_in_view(kRowCount); ++r) {
        const Row& row = kRows[size_t(r)];
        const int y = g_list.y(r);
        const bool row_chosen = r == g_list.row;
        row_bar(listed, kBarLeft, kBarRight, y);
        if (row.kind == Kind::kDefault) {
            boxed_word(listed, kNameX, y, kRowRight - kNameX, kLabel, in_text_language(row.name), kLabelText,
                       row_chosen);
            continue;
        }
        boxed_word(listed, kNameX, y, kNameWidth, kLabel, in_text_language(row.name), kLabelText);
        if (row.kind == Kind::kMouseSpeed) {
            speed_box(listed, y, row_chosen);
            continue;
        }
        if (row.kind == Kind::kMouseLook) {
            const bool on = controller.mouse_aims();
            boxed_word(listed, kKeysX, y, kRowRight - kKeysX, on ? kLit : kDim, in_text_language(on ? u"On" : u"Off"),
                       on ? kLitText : kDimText, row_chosen);
            continue;
        }
        for (int column = 0; column < 2; ++column) {
            const bool chosen = row_chosen && column == g_column;
            const int x = column == 0 ? kKeysX : kPadX;
            if (chosen && g_waiting) {
                boxed_word(listed, x, y, kCellWidth, kLit, u"...", kLitText, true);
                continue;
            }
            const Label label = cell_label(row, column);
            if (label.text.empty()) {
                boxed_word(listed, x, y, kCellWidth, kDim, u"-", kDimText, chosen);
            } else {
                boxed_label(listed, x, y, kCellWidth, kLit, label, kLitText, chosen);
            }
        }
    }
    listed.link();

    g_help.show(current_help());
    g_help.draw(kHelpX, kHelpTop, kHelpWidth, kHelpLines, kHelpStep);
    shapes.link(4);
}

}  // namespace controls_screen
