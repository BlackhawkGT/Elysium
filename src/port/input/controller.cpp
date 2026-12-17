#include "input/controller.h"

#include "platform/name_value_lines.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace input {
namespace {

constexpr int kFullAmount = 32767;

const char* const kActionNames[kActionCount] = {
    "select", "l3", "r3", "start", "up", "right", "down", "left", "l2", "r2", "l1", "r1",
    "triangle", "circle", "cross", "square",
    "left-stick-up", "left-stick-down", "left-stick-left", "left-stick-right",
    "right-stick-up", "right-stick-down", "right-stick-left", "right-stick-right",
};

const char* const kPlayerActionNames[kPlayerActionCount] = {
    "forward", "back", "move-left", "move-right", "turn-left", "turn-right", "jump", "buster", "special-weapon",
    "lock-on", "talk", "look", "aim-up", "aim-down", "level-aim", "pause", "sub-screen",
};

// The button each of the player's actions makes, from the game's first analog button layout (US program file offset
// 0x5BCA8, layout 3). The action button also uses the Jet Skates, since the game turns it into L3 itself.
constexpr uint16_t kActionButtons[kPlayerActionCount] = {
    kUp, kDown, kLeft, kRight, kL1, kR1, kCross, kSquare, kTriangle, kR2, kCircle, kL2, 0, 0, kR3, kStart, kSelect,
};

// SDL's mouse buttons 1 to 5
const char* const kMouseNames[] = {"left", "middle", "right", "x1", "x2"};

// The first 16 actions are the buttons, in the order of their PadButton values
uint16_t button_of(int action)
{
    return uint16_t(1u << action);
}

uint8_t stick_byte(double v)
{
    return uint8_t(std::clamp(std::lround(127.5 + v * 127.5), 0L, 255L));
}

Control key(SDL_Scancode scancode)
{
    return {Control::Kind::Key, int(scancode)};
}

Control button(SDL_GamepadButton b)
{
    return {Control::Kind::GamepadButton, int(b)};
}

Control axis(SDL_GamepadAxis a, bool positive)
{
    return {positive ? Control::Kind::GamepadAxisPositive : Control::Kind::GamepadAxisNegative, int(a)};
}

// "a, b,c" as its parts, trimmed, the empty ones left out
std::vector<std::string> list_parts(const std::string& list)
{
    std::vector<std::string> parts;
    std::istringstream in(list);
    for (std::string part; std::getline(in, part, ',');) {
        part = name_value_lines::trim(part);
        if (!part.empty()) {
            parts.push_back(part);
        }
    }
    return parts;
}

}  // namespace

std::array<uint8_t, 8> ControllerState::pad_report() const
{
    const uint16_t released = uint16_t(~buttons);
    if (!analog) {
        return {0x00, 0x41, uint8_t(released), uint8_t(released >> 8), 0x80, 0x80, 0x80, 0x80};
    }
    return {0x00, 0x73, uint8_t(released), uint8_t(released >> 8), right_x, right_y, left_x, left_y};
}

const char* action_name(Action action)
{
    return kActionNames[int(action)];
}

const char* player_action_name(PlayerAction action)
{
    return kPlayerActionNames[int(action)];
}

bool player_action_of(Action button, PlayerAction& action)
{
    if (int(button) >= 16) {
        return false;
    }
    for (int each = 0; each < kPlayerActionCount; ++each) {
        if (kActionButtons[each] == button_of(int(button))) {
            action = PlayerAction(each);
            return true;
        }
    }
    return false;
}

std::string control_name(const Control& control)
{
    switch (control.kind) {
    case Control::Kind::Key:
        return std::string("key:") + SDL_GetScancodeName(SDL_Scancode(control.code));
    case Control::Kind::GamepadButton: {
        const char* name = SDL_GetGamepadStringForButton(SDL_GamepadButton(control.code));
        return std::string("button:") + (name ? name : "?");
    }
    case Control::Kind::GamepadAxisPositive:
    case Control::Kind::GamepadAxisNegative: {
        const char* name = SDL_GetGamepadStringForAxis(SDL_GamepadAxis(control.code));
        return std::string("axis:") + (name ? name : "?") +
               (control.kind == Control::Kind::GamepadAxisPositive ? "+" : "-");
    }
    case Control::Kind::MouseButton:
        return std::string("mouse:") + (control.code >= 1 && control.code <= 5 ? kMouseNames[control.code - 1] : "?");
    default:
        return {};
    }
}

bool control_from_name(const std::string& name, Control& control)
{
    if (name.rfind("key:", 0) == 0) {
        const SDL_Scancode scancode = SDL_GetScancodeFromName(name.c_str() + 4);
        control = key(scancode);
        return scancode != SDL_SCANCODE_UNKNOWN;
    }
    if (name.rfind("button:", 0) == 0) {
        const SDL_GamepadButton b = SDL_GetGamepadButtonFromString(name.c_str() + 7);
        control = button(b);
        return b != SDL_GAMEPAD_BUTTON_INVALID;
    }
    if (name.rfind("axis:", 0) == 0 && name.size() > 6 && (name.back() == '+' || name.back() == '-')) {
        const SDL_GamepadAxis a = SDL_GetGamepadAxisFromString(name.substr(5, name.size() - 6).c_str());
        control = axis(a, name.back() == '+');
        return a != SDL_GAMEPAD_AXIS_INVALID;
    }
    if (name.rfind("mouse:", 0) == 0) {
        const auto found = std::find_if(std::begin(kMouseNames), std::end(kMouseNames),
                                        [&](const char* each) { return name.compare(6, std::string::npos, each) == 0; });
        control = {Control::Kind::MouseButton, int(found - std::begin(kMouseNames)) + 1};
        return found != std::end(kMouseNames);
    }
    return false;
}

std::vector<Control> held_controls(const InputSource& source, Device device)
{
    std::vector<Control> held;
    if (device == Device::Keyboard) {
        for (int code = SDL_SCANCODE_A; code < SDL_SCANCODE_COUNT; ++code) {
            const bool program_key = (code >= SDL_SCANCODE_F1 && code <= SDL_SCANCODE_F12) ||
                                     code == SDL_SCANCODE_LGUI || code == SDL_SCANCODE_RGUI;
            if (!program_key && source.key_down(code)) {
                held.push_back(key(SDL_Scancode(code)));
            }
        }
        for (int b = SDL_BUTTON_LEFT; b <= SDL_BUTTON_X2; ++b) {
            if (source.mouse_button_down(b)) {
                held.push_back({Control::Kind::MouseButton, b});
            }
        }
        return held;
    }
    for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b) {
        if (source.gamepad_button_down(b)) {
            held.push_back(button(SDL_GamepadButton(b)));
        }
    }
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a) {
        const int value = source.gamepad_axis(a);
        if (value > kPressedAmount) {
            held.push_back(axis(SDL_GamepadAxis(a), true));
        } else if (value < -kPressedAmount) {
            held.push_back(axis(SDL_GamepadAxis(a), false));
        }
    }
    return held;
}

// ---- SDL ------------------------------------------------------------------------------------------------------

SdlInputSource::SdlInputSource()
{
    int count = 0;
    if (SDL_JoystickID* ids = SDL_GetGamepads(&count)) {
        for (int i = 0; i < count; ++i) {
            open(ids[i]);
        }
        SDL_free(ids);
    }
}

void SdlInputSource::open(uint32_t id)
{
    for (SDL_Gamepad* pad : gamepads_) {
        if (SDL_GetGamepadID(pad) == id) {
            return;
        }
    }
    if (SDL_Gamepad* pad = SDL_OpenGamepad(id)) {
        gamepads_.push_back(pad);
    }
}

SdlInputSource::~SdlInputSource()
{
    for (SDL_Gamepad* pad : gamepads_) {
        SDL_CloseGamepad(pad);
    }
}

void SdlInputSource::handle_event(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_GAMEPAD_ADDED) {
        open(event.gdevice.which);
    } else if (event.type == SDL_EVENT_GAMEPAD_REMOVED) {
        for (auto it = gamepads_.begin(); it != gamepads_.end(); ++it) {
            if (SDL_GetGamepadID(*it) == event.gdevice.which) {
                SDL_CloseGamepad(*it);
                gamepads_.erase(it);
                break;
            }
        }
    }
}

bool SdlInputSource::key_down(int scancode) const
{
    int count = 0;
    const bool* keys = SDL_GetKeyboardState(&count);
    return scancode >= 0 && scancode < count && keys[scancode];
}

bool SdlInputSource::gamepad_button_down(int b) const
{
    for (SDL_Gamepad* pad : gamepads_) {
        if (SDL_GetGamepadButton(pad, SDL_GamepadButton(b))) {
            return true;
        }
    }
    return false;
}

// Only while the program has the keyboard's focus, so a click into another window counts for nothing
bool SdlInputSource::mouse_button_down(int b) const
{
    return SDL_GetKeyboardFocus() && (SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_MASK(b)) != 0;
}

int SdlInputSource::gamepad_type() const
{
    return gamepads_.empty() ? int(SDL_GAMEPAD_TYPE_UNKNOWN) : int(SDL_GetGamepadType(gamepads_.front()));
}

int SdlInputSource::gamepad_axis(int a) const
{
    int furthest = 0;
    for (SDL_Gamepad* pad : gamepads_) {
        const int value = SDL_GetGamepadAxis(pad, SDL_GamepadAxis(a));
        if (std::abs(value) > std::abs(furthest)) {
            furthest = value;
        }
    }
    return furthest;
}

// The large motor is the slow, heavy one, the small motor the fast buzz
void SdlInputSource::rumble(bool small, int large) const
{
    const Uint16 heavy = Uint16(std::clamp(large, 0, 255) * 257), light = small ? 0xFFFF : 0;
    for (SDL_Gamepad* pad : gamepads_) {
        SDL_RumbleGamepad(pad, heavy, light, heavy || light ? 100 : 0);
    }
}

// ---- Controller -----------------------------------------------------------------------------------------------

Controller::Controller(const InputSource& source) : source_(source)
{
    use_game_layout();
    use_default_controls();
}

void Controller::clear()
{
    for (auto& controls : bindings_) {
        controls.fill(Control{});
    }
}

void Controller::use_game_layout(bool english)
{
    clear();
    const struct {
        Action action;
        Control control;
    } gamepad[] = {
        {Action::Cross, button(SDL_GAMEPAD_BUTTON_SOUTH)},
        {Action::Circle, button(SDL_GAMEPAD_BUTTON_EAST)},
        {Action::Square, button(SDL_GAMEPAD_BUTTON_WEST)},
        {Action::Triangle, button(SDL_GAMEPAD_BUTTON_NORTH)},
        {Action::L1, button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)},
        {Action::R1, button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)},
        {Action::L2, axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, true)},
        {Action::R2, axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, true)},
        {Action::Start, button(SDL_GAMEPAD_BUTTON_START)},
        {Action::Select, button(SDL_GAMEPAD_BUTTON_BACK)},
        {Action::L3, button(SDL_GAMEPAD_BUTTON_LEFT_STICK)},
        {Action::R3, button(SDL_GAMEPAD_BUTTON_RIGHT_STICK)},
        {Action::Up, button(SDL_GAMEPAD_BUTTON_DPAD_UP)},
        {Action::Down, button(SDL_GAMEPAD_BUTTON_DPAD_DOWN)},
        {Action::Left, button(SDL_GAMEPAD_BUTTON_DPAD_LEFT)},
        {Action::Right, button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)},
        {Action::LeftStickUp, axis(SDL_GAMEPAD_AXIS_LEFTY, false)},
        {Action::LeftStickDown, axis(SDL_GAMEPAD_AXIS_LEFTY, true)},
        {Action::LeftStickLeft, axis(SDL_GAMEPAD_AXIS_LEFTX, false)},
        {Action::LeftStickRight, axis(SDL_GAMEPAD_AXIS_LEFTX, true)},
        {Action::RightStickUp, axis(SDL_GAMEPAD_AXIS_RIGHTY, false)},
        {Action::RightStickDown, axis(SDL_GAMEPAD_AXIS_RIGHTY, true)},
        {Action::RightStickLeft, axis(SDL_GAMEPAD_AXIS_RIGHTX, false)},
        {Action::RightStickRight, axis(SDL_GAMEPAD_AXIS_RIGHTX, true)},
    };
    for (const auto& binding : gamepad) {
        bind(binding.action, 0, binding.control);
    }
    // Start has no key of its own. The player's Pause control gives it in the pause and in scenes that can be skipped.
    const Action confirm = english ? Action::Cross : Action::Circle;
    const Action cancel = english ? Action::Triangle : Action::Cross;
    const Action other = english ? Action::Circle : Action::Triangle;
    const struct {
        Action action;
        Control first, second;
    } keyboard[] = {
        {confirm, key(SDL_SCANCODE_RETURN), key(SDL_SCANCODE_SPACE)},
        {cancel, key(SDL_SCANCODE_ESCAPE), key(SDL_SCANCODE_BACKSPACE)},
        {other, key(SDL_SCANCODE_F), Control{}},
        {Action::Square, key(SDL_SCANCODE_LSHIFT), Control{}},
        {Action::L1, key(SDL_SCANCODE_PAGEUP), Control{}},
        {Action::R1, key(SDL_SCANCODE_PAGEDOWN), Control{}},
        {Action::L2, key(SDL_SCANCODE_Q), Control{}},
        {Action::R2, key(SDL_SCANCODE_E), Control{}},
        {Action::Select, key(SDL_SCANCODE_TAB), Control{}},
        {Action::Up, key(SDL_SCANCODE_UP), key(SDL_SCANCODE_W)},
        {Action::Down, key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_S)},
        {Action::Left, key(SDL_SCANCODE_LEFT), key(SDL_SCANCODE_A)},
        {Action::Right, key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_D)},
    };
    for (const auto& binding : keyboard) {
        bind(binding.action, 1, binding.first);
        bind(binding.action, 2, binding.second);
    }
}

void Controller::bind(Action action, int place, Control control)
{
    if (place >= 0 && place < kControlsPerAction) {
        bindings_[size_t(action)][size_t(place)] = control;
    }
}

const std::array<Control, Controller::kControlsPerAction>& Controller::bindings(Action action) const
{
    return bindings_[size_t(action)];
}

void Controller::use_default_controls()
{
    const struct {
        PlayerAction action;
        Control keyboard;
        Control gamepad;
    } defaults[] = {
        {PlayerAction::Forward, key(SDL_SCANCODE_W), button(SDL_GAMEPAD_BUTTON_DPAD_UP)},
        {PlayerAction::Back, key(SDL_SCANCODE_S), button(SDL_GAMEPAD_BUTTON_DPAD_DOWN)},
        {PlayerAction::MoveLeft, key(SDL_SCANCODE_A), button(SDL_GAMEPAD_BUTTON_DPAD_LEFT)},
        {PlayerAction::MoveRight, key(SDL_SCANCODE_D), button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)},
        {PlayerAction::TurnLeft, key(SDL_SCANCODE_LEFT), button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)},
        {PlayerAction::TurnRight, key(SDL_SCANCODE_RIGHT), button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)},
        {PlayerAction::Jump, key(SDL_SCANCODE_SPACE), button(SDL_GAMEPAD_BUTTON_SOUTH)},
        {PlayerAction::Buster, {Control::Kind::MouseButton, SDL_BUTTON_LEFT}, button(SDL_GAMEPAD_BUTTON_WEST)},
        {PlayerAction::SpecialWeapon, key(SDL_SCANCODE_Q), button(SDL_GAMEPAD_BUTTON_NORTH)},
        {PlayerAction::LockOn, {Control::Kind::MouseButton, SDL_BUTTON_RIGHT}, axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, true)},
        {PlayerAction::Talk, key(SDL_SCANCODE_E), button(SDL_GAMEPAD_BUTTON_EAST)},
        {PlayerAction::Look, key(SDL_SCANCODE_C), axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, true)},
        {PlayerAction::AimUp, key(SDL_SCANCODE_UP), Control{}},
        {PlayerAction::AimDown, key(SDL_SCANCODE_DOWN), Control{}},
        {PlayerAction::LevelAim, {Control::Kind::MouseButton, SDL_BUTTON_MIDDLE}, button(SDL_GAMEPAD_BUTTON_RIGHT_STICK)},
        {PlayerAction::Pause, key(SDL_SCANCODE_ESCAPE), button(SDL_GAMEPAD_BUTTON_START)},
        {PlayerAction::SubScreen, key(SDL_SCANCODE_TAB), button(SDL_GAMEPAD_BUTTON_BACK)},
    };
    for (const auto& each : defaults) {
        controls_[size_t(each.action)] = {each.keyboard, each.gamepad};
    }
    moves_with_right_stick_ = false;
    mouse_aims_ = true;
    mouse_speed_ = 50;
}

const Control& Controller::control(PlayerAction action, Device device) const
{
    return controls_[size_t(action)][size_t(device)];
}

void Controller::set_control(PlayerAction action, Device device, Control control)
{
    const size_t column = size_t(device);
    Control& place = controls_[size_t(action)][column];
    if (control.kind != Control::Kind::None) {
        for (auto& other : controls_) {
            if (&other[column] != &place && other[column] == control) {
                other[column] = place;
            }
        }
    }
    place = control;
}

int Controller::amount(const Control& c) const
{
    switch (c.kind) {
    case Control::Kind::Key:
        return source_.key_down(c.code) ? kFullAmount : 0;
    case Control::Kind::MouseButton:
        return source_.mouse_button_down(c.code) ? kFullAmount : 0;
    case Control::Kind::GamepadButton:
        return source_.gamepad_button_down(c.code) ? kFullAmount : 0;
    case Control::Kind::GamepadAxisPositive:
        return std::clamp(source_.gamepad_axis(c.code), 0, kFullAmount);
    case Control::Kind::GamepadAxisNegative:
        return std::clamp(-source_.gamepad_axis(c.code), 0, kFullAmount);
    case Control::Kind::None:
        break;
    }
    return 0;
}

int Controller::amount(Action action) const
{
    int most = 0;
    for (const Control& c : bindings_[size_t(action)]) {
        most = std::max(most, amount(c));
    }
    return most;
}

int Controller::amount(PlayerAction action) const
{
    const auto& columns = controls_[size_t(action)];
    return std::max(amount(columns[0]), amount(columns[1]));
}

int Controller::amount_without(Action action, PlayerAction left_out) const
{
    const auto& out = controls_[size_t(left_out)];
    int most = 0;
    for (const Control& c : bindings_[size_t(action)]) {
        if (std::find(out.begin(), out.end(), c) == out.end()) {
            most = std::max(most, amount(c));
        }
    }
    return most;
}

bool Controller::pressed_apart(PlayerAction action) const
{
    for (const Control& c : controls_[size_t(action)]) {
        bool bound = false;
        for (const auto& controls : bindings_) {
            bound = bound || std::find(controls.begin(), controls.end(), c) != controls.end();
        }
        if (!bound && amount(c) > kPressedAmount) {
            return true;
        }
    }
    return false;
}

void Controller::shape(double& sx, double& sy) const
{
    // Stretched from a circle to a square, since MegaMan runs only past 104 of 127 along an axis
    const double larger = std::max(std::fabs(sx), std::fabs(sy));
    if (larger == 0) {
        return;
    }
    const double square = std::sqrt(sx * sx + sy * sy) / larger;
    sx = std::clamp(sx * square, -1.0, 1.0);
    sy = std::clamp(sy * square, -1.0, 1.0);
}

void Controller::stick(Action up, Action down, Action left, Action right, uint8_t& x, uint8_t& y) const
{
    double sx = double(amount(right) - amount(left)) / kFullAmount;
    double sy = double(amount(down) - amount(up)) / kFullAmount;
    shape(sx, sy);
    x = stick_byte(sx);
    y = stick_byte(sy);
}

ControllerState Controller::read(Mode mode, MousePush mouse) const
{
    if (mode == Mode::kPlaying) {
        return read_playing(mouse);
    }
    ControllerState state;
    state.analog = analog_;
    // In the pause and in skippable scenes, the Pause control gives Start, and does nothing else in the menus
    const bool pause_starts = mode == Mode::kPause || mode == Mode::kScene;
    for (int action = 0; action < 16; ++action) {
        const int pressed =
            pause_starts ? amount_without(Action(action), PlayerAction::Pause) : amount(Action(action));
        if (pressed > kPressedAmount) {
            state.buttons |= button_of(action);
        }
    }
    if (pause_starts && amount(PlayerAction::Pause) > kPressedAmount) {
        state.buttons |= kStart;
    }
    // The sub-screen also closes with the player's own control that opens it
    if (mode == Mode::kSubScreen && pressed_apart(PlayerAction::SubScreen)) {
        state.buttons |= kSelect;
    }
    stick(Action::LeftStickUp, Action::LeftStickDown, Action::LeftStickLeft, Action::LeftStickRight, state.left_x,
          state.left_y);
    stick(Action::RightStickUp, Action::RightStickDown, Action::RightStickLeft, Action::RightStickRight,
          state.right_x, state.right_y);
    return state;
}

ControllerState Controller::read_playing(MousePush mouse) const
{
    ControllerState state;
    state.analog = analog_;
    for (int action = 0; action < kPlayerActionCount; ++action) {
        if (kActionButtons[action] != 0 && amount(PlayerAction(action)) > kPressedAmount) {
            state.buttons |= kActionButtons[action];
        }
    }
    // The DualShock's left stick moves, its right one turns and looks up and down
    const bool right = moves_with_right_stick_;
    auto axis_share = [&](SDL_GamepadAxis a) { return double(source_.gamepad_axis(a)) / kFullAmount; };
    double move_x = axis_share(right ? SDL_GAMEPAD_AXIS_RIGHTX : SDL_GAMEPAD_AXIS_LEFTX);
    double move_y = axis_share(right ? SDL_GAMEPAD_AXIS_RIGHTY : SDL_GAMEPAD_AXIS_LEFTY);
    double aim_x = axis_share(right ? SDL_GAMEPAD_AXIS_LEFTX : SDL_GAMEPAD_AXIS_RIGHTX);
    double aim_y = axis_share(right ? SDL_GAMEPAD_AXIS_LEFTY : SDL_GAMEPAD_AXIS_RIGHTY);
    shape(move_x, move_y);
    shape(aim_x, aim_y);
    // The keys for looking up and down push the right stick all the way
    aim_y += double(amount(PlayerAction::AimDown) - amount(PlayerAction::AimUp)) / kFullAmount;
    state.left_x = stick_byte(std::clamp(move_x, -1.0, 1.0));
    state.left_y = stick_byte(std::clamp(move_y, -1.0, 1.0));
    state.right_x = stick_byte(std::clamp(aim_x, -1.0, 1.0));
    state.right_y = stick_byte(std::clamp(aim_y, -1.0, 1.0));
    // An axis the mouse pushes is the mouse's alone
    if (mouse.x != 0x80) {
        (mouse.left_stick ? state.left_x : state.right_x) = mouse.x;
    }
    if (mouse.y != 0x80) {
        (mouse.left_stick ? state.left_y : state.right_y) = mouse.y;
    }
    return state;
}

std::string Controller::controls_text() const
{
    std::string text =
        "# Controls: key:<key name>, mouse:left, middle, right, x1 or x2, button:<gamepad button>,\n"
        "# axis:<gamepad stick or trigger>+ or -. move is the gamepad stick that moves; the other one turns and looks\n"
        "# up and down. aim = mouse also turns and looks with the mouse.\n"
        "# mouse-speed is the turn for 10 counts of the mouse, in the game's angle units (4096 a turn).\n";
    for (int action = 0; action < kPlayerActionCount; ++action) {
        text += std::string(kPlayerActionNames[action]) + " =";
        bool first = true;
        for (const Control& c : controls_[size_t(action)]) {
            if (c.kind != Control::Kind::None) {
                text += (first ? " " : ", ") + control_name(c);
                first = false;
            }
        }
        text += "\n";
    }
    text += std::string("move = stick:") + (moves_with_right_stick_ ? "right" : "left") + "\n";
    text += std::string("aim = ") + (mouse_aims_ ? "mouse, " : "") + "stick:" +
            (moves_with_right_stick_ ? "left" : "right") + "\n";
    text += "mouse-speed = " + std::to_string(mouse_speed_) + "\n";
    return text;
}

void show_controller_in_title(SDL_Window* window, const Controller& controller)
{
    const ControllerState pad = controller.read();
    char title[128];
    std::snprintf(title, sizeof(title), "PS1 buttons %04X  left stick %02X %02X  right stick %02X %02X", pad.buttons,
                  pad.left_x, pad.left_y, pad.right_x, pad.right_y);
    SDL_SetWindowTitle(window, title);
}

bool Controller::load_controls(const std::filesystem::path& path, std::string& error)
{
    std::ifstream in(path);
    if (!in) {
        error = "Could not open " + path.string();
        return false;
    }
    // Actions the file leaves out keep the controls they have
    auto controls = controls_;
    bool right_stick = moves_with_right_stick_, mouse = mouse_aims_;
    int speed = mouse_speed_;
    const bool read = name_value_lines::read(in, [&](const name_value_lines::Line& line) {
        const std::string where = path.string() + " line " + std::to_string(line.number) + ": ";
        if (!line.has_equals) {
            error = where + "no \"=\"";
            return false;
        }
        const std::string& name = line.name;
        const std::vector<std::string> parts = list_parts(line.value);
        if (name == "move" || name == "aim") {
            bool with_mouse = false;
            for (const std::string& part : parts) {
                if (name == "aim" && part == "mouse") {
                    with_mouse = true;
                } else if (part == "stick:left" || part == "stick:right") {
                    right_stick = (part == "stick:right") == (name == "move");
                } else {
                    error = where + "can't use \"" + part + "\"";
                    return false;
                }
            }
            if (name == "aim") {
                mouse = with_mouse;
            }
            return true;
        }
        if (name == "mouse-speed") {
            char* end = nullptr;
            const long value = parts.size() == 1 ? std::strtol(parts[0].c_str(), &end, 10) : 0;
            if (parts.size() != 1 || *end != 0 || value < 1 || value > 100) {
                error = where + "the mouse speed is a number from 1 to 100";
                return false;
            }
            speed = int(value);
            return true;
        }
        // A skates line has nothing to set, since the action button also uses the Jet Skates
        if (name == "skates") {
            return true;
        }
        const auto found = std::find_if(std::begin(kPlayerActionNames), std::end(kPlayerActionNames),
                                        [&](const char* each) { return name == each; });
        if (found == std::end(kPlayerActionNames)) {
            error = where + "unknown action \"" + name + "\"";
            return false;
        }
        auto& columns = controls[size_t(found - std::begin(kPlayerActionNames))];
        columns = {};
        for (const std::string& part : parts) {
            Control control;
            if (!control_from_name(part, control)) {
                error = where + "can't use \"" + part + "\"";
                return false;
            }
            Control& place = columns[size_t(control.device())];
            if (place.kind != Control::Kind::None) {
                error = where + "one key or mouse button and one gamepad control at most";
                return false;
            }
            place = control;
        }
        return true;
    });
    if (!read) {
        return false;
    }
    controls_ = controls;
    moves_with_right_stick_ = right_stick;
    mouse_aims_ = mouse;
    mouse_speed_ = speed;
    return true;
}

}  // namespace input
