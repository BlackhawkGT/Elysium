#pragma once
// Turns the player's gamepad, keyboard and mouse into the PS1 controller the game reads, with two sets of bindings.
// The PS1 controller's own serve the menus and scenes, and the player's controls serve playing MegaMan.
#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct SDL_Window;

union SDL_Event;
struct SDL_Gamepad;

namespace input {

// A trigger or stick bound to a button counts as pressed past halfway
constexpr int kPressedAmount = 16384;

// The PS1 controller's buttons, as the game's controller state has them (1 = pressed)
enum PadButton : uint16_t {
    kSelect = 0x0001,
    kL3 = 0x0002,  // pressing the left stick
    kR3 = 0x0004,  // pressing the right stick
    kStart = 0x0008,
    kUp = 0x0010,
    kRight = 0x0020,
    kDown = 0x0040,
    kLeft = 0x0080,
    kL2 = 0x0100,
    kR2 = 0x0200,
    kL1 = 0x0400,
    kR1 = 0x0800,
    kTriangle = 0x1000,
    kCircle = 0x2000,
    kCross = 0x4000,
    kSquare = 0x8000,
};

// What the game reads from the controller
struct ControllerState {
    uint16_t buttons = 0;  // PadButton values added together
    // The sticks as a DualShock reports them, 0 all the way left (or up), 0x80 the middle, 0xFF right (or down)
    uint8_t right_x = 0x80, right_y = 0x80, left_x = 0x80, left_y = 0x80;
    bool analog = true;  // the game reads the sticks only in analog mode

    // The bytes a DualShock sends, the status (0), the controller type (0x73 analog, 0x41 digital), the buttons
    // with 0 meaning pressed (low byte first), then right x, right y, left x, left y
    std::array<uint8_t, 8> pad_report() const;
};

// The stick bytes the mouse gives while playing, 0x80 on an axis it leaves to the stick, and which stick takes them
struct MousePush {
    uint8_t x = 0x80, y = 0x80;
    bool left_stick = false;
};

// Everything a control can be bound to, the 16 buttons and then the 8 stick directions
enum class Action {
    Select, L3, R3, Start, Up, Right, Down, Left, L2, R2, L1, R1, Triangle, Circle, Cross, Square,
    LeftStickUp, LeftStickDown, LeftStickLeft, LeftStickRight,
    RightStickUp, RightStickDown, RightStickLeft, RightStickRight,
};
constexpr int kActionCount = 24;
// The names in the controls file, such as "cross" and "left-stick-up"
const char* action_name(Action action);

// What the player does with MegaMan
enum class PlayerAction {
    Forward, Back, MoveLeft, MoveRight, TurnLeft, TurnRight, Jump, Buster, SpecialWeapon, LockOn, Talk, Look,
    AimUp, AimDown, LevelAim, Pause, SubScreen,
};
constexpr int kPlayerActionCount = 17;
// The names in the player's controls file, such as "forward" and "special-weapon"
const char* player_action_name(PlayerAction action);
// The player action that presses this PS1 button while playing (Jump presses Cross); false for buttons none presses
bool player_action_of(Action button, PlayerAction& action);

// The player's controls come in two columns, the keyboard's (which also takes the mouse's buttons) and the gamepad's
enum class Device { Keyboard, Gamepad };

// One physical control
struct Control {
    enum class Kind : uint8_t { None, Key, GamepadButton, GamepadAxisPositive, GamepadAxisNegative, MouseButton };
    Kind kind = Kind::None;
    int code = 0;  // an SDL_Scancode, SDL_GamepadButton, SDL_GamepadAxis or SDL mouse button
    bool operator==(const Control&) const = default;
    Device device() const
    {
        return kind == Kind::Key || kind == Kind::MouseButton ? Device::Keyboard : Device::Gamepad;
    }
};
// The names in the controls files, such as "key:Z", "button:a", "axis:leftx+" and "mouse:left"
std::string control_name(const Control& control);
bool control_from_name(const std::string& name, Control& control);

// Where the keys, buttons and sticks are read from, SDL in the game and a made-up source in the tests
class InputSource {
public:
    virtual ~InputSource() = default;
    virtual bool key_down(int scancode) const = 0;
    virtual bool gamepad_button_down(int button) const = 0;  // on any connected gamepad
    virtual int gamepad_axis(int axis) const = 0;            // -32768..32767, the gamepad pushed furthest
    virtual bool mouse_button_down(int /*button*/) const { return false; }
    // What kind of gamepad the first connected one is (an SDL_GamepadType), for the names of its buttons
    virtual int gamepad_type() const { return 0; }
    // A DualShock's two vibration motors, the small one on or off and the large one at 0..255
    virtual void rumble(bool /*small*/, int /*large*/) const {}
};

// Reads the keyboard, the mouse's buttons and every connected gamepad through SDL3 (needs SDL_INIT_GAMEPAD)
class SdlInputSource : public InputSource {
public:
    SdlInputSource();  // opens the gamepads that are already plugged in
    SdlInputSource(const SdlInputSource&) = delete;
    SdlInputSource& operator=(const SdlInputSource&) = delete;
    ~SdlInputSource() override;
    // Opens gamepads as they are plugged in and closes them when they go
    void handle_event(const SDL_Event& event);
    bool key_down(int scancode) const override;
    bool gamepad_button_down(int button) const override;
    int gamepad_axis(int axis) const override;
    bool mouse_button_down(int button) const override;
    int gamepad_type() const override;
    // On every connected gamepad, for a little longer than a frame of the game, which asks again each frame it vibrates
    void rumble(bool small, int large) const override;

private:
    void open(uint32_t id);
    std::vector<SDL_Gamepad*> gamepads_;
};

// The controls held now on a device, leaving out the F keys and system keys, which stay free for the program
std::vector<Control> held_controls(const InputSource& source, Device device);

// What the game is doing, for which bindings make its buttons
enum class Mode {
    kMenus,      // menus, message boxes, scenes and the demos, with the PS1 controller's bindings
    kPause,      // the pause, with those bindings, but the player's Pause control gives Start, which closes it
    kScene,      // a scene the game lets the player skip, as the pause, with Start skipping it
    kSubScreen,  // the sub-screen, with the PS1 controller's bindings; the player's Sub-screen control also closes it
    kPlaying,    // the player controls MegaMan with the player's controls
};

class Controller {
public:
    static constexpr int kControlsPerAction = 3;

    explicit Controller(const InputSource& source);
    const InputSource& source() const { return source_; }

    // The PS1 layout on a gamepad, and on the keyboard Enter or Space to confirm, Escape or Backspace to go back
    void use_game_layout(bool english = true);
    void clear();
    // Binds a control to an action in one of its 3 places, replacing what was there
    void bind(Action action, int place, Control control);
    const std::array<Control, kControlsPerAction>& bindings(Action action) const;

    // The player's controls for playing MegaMan, where the PS1 had the buttons, plus W A S D and the mouse
    void use_default_controls();
    const Control& control(PlayerAction action, Device device) const;
    // Gives the action this control; another action of the same column that had it takes the action's old one
    void set_control(PlayerAction action, Device device, Control control);
    // Which of the gamepad's sticks moves; the other one turns and looks up and down
    bool moves_with_right_stick() const { return moves_with_right_stick_; }
    void set_moves_with_right_stick(bool right) { moves_with_right_stick_ = right; }
    // Whether moving the mouse turns and looks up and down while playing, and by how many of the game's angle units
    // (4096 a turn) for 10 of the mouse's counts (1 to 100)
    bool mouse_aims() const { return mouse_aims_; }
    void set_mouse_aims(bool on) { mouse_aims_ = on; }
    int mouse_speed() const { return mouse_speed_; }
    void set_mouse_speed(int speed) { mouse_speed_ = std::clamp(speed, 1, 100); }

    void set_analog(bool analog) { analog_ = analog; }
    bool analog() const { return analog_; }
    ControllerState read() const { return read(Mode::kMenus); }
    ControllerState read(Mode mode, MousePush mouse = {}) const;
    void rumble(bool small, int large) const { source_.rumble(small, large); }

    // The player's controls file has lines such as "jump = key:Space, button:a" and "mouse-speed = 50"
    std::string controls_text() const;
    bool load_controls(const std::filesystem::path& path, std::string& error);

private:
    // How far an action is pressed, 0..32767, where keys and buttons are all or nothing
    int amount(const Control& control) const;
    int amount(Action action) const;
    int amount(PlayerAction action) const;
    // The same for a PS1 button, leaving out the controls of one of the player's actions
    int amount_without(Action action, PlayerAction left_out) const;
    // Whether an action of the player's is pressed with a control the PS1 controller's bindings don't use
    bool pressed_apart(PlayerAction action) const;
    // The circle a stick moves in stretched to the DualShock's square
    void shape(double& x, double& y) const;
    void stick(Action up, Action down, Action left, Action right, uint8_t& x, uint8_t& y) const;
    ControllerState read_playing(MousePush mouse) const;

    const InputSource& source_;
    std::array<std::array<Control, kControlsPerAction>, kActionCount> bindings_{};
    std::array<std::array<Control, 2>, kPlayerActionCount> controls_{};
    bool moves_with_right_stick_ = false;
    bool mouse_aims_ = true;
    int mouse_speed_ = 50;
    bool analog_ = true;
};

void show_controller_in_title(SDL_Window* window, const Controller& controller);

}  // namespace input
