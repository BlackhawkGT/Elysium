#pragma once
// The game's controllers. The PS1's controller library is answered from input::Controller.

#ifdef __cplusplus
extern "C" {
#endif
// Fills the game's controller buffers with this frame's report; once a frame before the game reads them
void ReadControllers(void);
#ifdef __cplusplus
}

#include <cstdint>
#include <string>

namespace input {
class Controller;
enum class Device;
}

namespace game_input {

// The controller the game reads, whose controls the controls screen changes. Called once before the game starts
void connect(input::Controller& controller);
input::Controller& controller();
// Something was pressed on the keyboard, mouse or a gamepad; the game's text names the last device's controls
void used(input::Device device);
input::Device last_device();
// The controls screen changed the player's controls; the game loop then saves them
void controls_changed();
bool take_controls_changed();
// While the controls screen waits for a key or button, the game reads nothing pressed. Afterwards what is still held
// counts only once it is let go.
void set_waiting(bool waiting);
// The mouse moved this far, in the window's units
void move_mouse(float x, float y);
// Whether the mouse is kept in the window to turn and aim, as while the player controls MegaMan with the mouse aiming
bool mouse_held();
// Whether nothing takes the pointer, as while the mouse aims and the game plays an area, its scenes and doors included
bool pointer_unused();

// Presses for checking the game without playing it. "start@330,cross@500" presses Start in the game's frame 330 and
// Cross in frame 500, for a few frames each (the controls file's button names). False when it can't be read.
bool add_presses(const std::string& presses);

// Sends the vibration the game set in its last frame to the gamepads right after SDL reads them, since SDL skips
// reading a gamepad while a change is still going out to it.
void send_vibration();

// The mouse over the game's frame, in the game frame's PS1 pixels as its 2D has them (before narrowing for widescreen)
struct Pointer {
    float x = 0, y = 0;
    bool over = false;     // over the frame
    bool moved = false;    // since the game's last frame
    bool clicked = false;  // the left button went down
    bool back = false;     // the right button went down
    bool held = false;     // the left button is down
    int wheel = 0;         // notches, away from the player positive
};
void point(float x, float y, bool over);
void click();
void release();
void click_back();
void scroll(int notches);
const Pointer& pointer();
// The mouse shows a hand while something under it can be clicked; asked for in each frame it is wanted
void want_hand();
// After each of the game's frames, what happened in it is used up
void pointer_frame_done();
// While the mouse is held the pointer is a transparent image, since hiding it can stall the screen for up to 100 ms
// with G-SYNC in a window
void blank_pointer(bool blank);

}  // namespace game_input
#endif
