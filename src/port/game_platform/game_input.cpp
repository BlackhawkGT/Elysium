// The first controller port reads input::Controller as a DualShock in analog mode sends. It gives the player's
// controls while the player controls MegaMan and the PS1 controller's buttons elsewhere. The second port is empty.
#include "game_platform/debug/tour.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_input.h"

#include "game_platform/game_objects.h"
#include "game_platform/mouse_look.h"
#include "game_platform/screens/ui_screens.h"

#include "input/controller.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <vector>

extern "C" {
#include "input_buttons_functions.h"
#include "ps1_libpad.h"
}

namespace {

input::Controller* g_controller = nullptr;
bool g_controls_changed = false;
// What the game read in its last frame, and the buttons held through a change of mode, which count once let go
input::Mode g_mode = input::Mode::kMenus;
uint16_t g_last_buttons = 0, g_held_over = 0;
bool g_waiting = false, g_waiting_ended = false;
float g_mouse_x = 0, g_mouse_y = 0;
bool g_used_any = false;
input::Device g_last_device = input::Device::Keyboard;

struct Press {
    int frame;
    uint16_t buttons;
};
std::vector<Press> g_presses;  // presses given on the command line
int g_frame = 0;               // the game's frames so far, counted by its reads of the first controller
constexpr int kPressFrames = 4;
uint8_t* g_buffers[2] = {};    // where the game reads each port's report (PadInitDirect)
const uint8_t* g_motors = nullptr;  // the first controller's two motor bytes (PadSetAct)

}  // namespace

namespace game_input {

void connect(input::Controller& controller)
{
    g_controller = &controller;
}

input::Controller& controller()
{
    return *g_controller;
}

void used(input::Device device)
{
    g_used_any = true;
    g_last_device = device;
}

input::Device last_device()
{
    // Before anything was pressed, a connected gamepad
    if (!g_used_any && g_controller && g_controller->source().gamepad_type() != 0) {
        return input::Device::Gamepad;
    }
    return g_last_device;
}

void controls_changed()
{
    g_controls_changed = true;
}

bool take_controls_changed()
{
    const bool changed = g_controls_changed;
    g_controls_changed = false;
    return changed;
}

void set_waiting(bool waiting)
{
    g_waiting_ended = g_waiting && !waiting;
    g_waiting = waiting;
}

void move_mouse(float x, float y)
{
    g_mouse_x += x;
    g_mouse_y += y;
}

// A message box or a shop's list the mouse can use
bool menu_wants_pointer()
{
    return MessageBoxWantsPointer() || ListShown();
}

bool mouse_held()
{
    return g_controller && g_controller->mouse_aims() && g_mode == input::Mode::kPlaying && !g_waiting &&
           !TourActive() && !menu_wants_pointer();
}

bool pointer_unused()
{
    return g_controller && g_controller->mouse_aims() && PlayingAnArea() && !menu_wants_pointer();
}

bool add_presses(const std::string& presses)
{
    size_t start = 0;
    while (start < presses.size()) {
        size_t end = presses.find(',', start);
        if (end == std::string::npos) {
            end = presses.size();
        }
        const std::string press = presses.substr(start, end - start);
        const size_t at = press.find('@');
        if (at == std::string::npos) {
            return false;
        }
        const std::string name = press.substr(0, at);
        int button = -1;
        for (int action = 0; action < 16; ++action) {
            if (name == input::action_name(input::Action(action))) {
                button = action;
            }
        }
        if (button < 0) {
            return false;
        }
        g_presses.push_back({std::atoi(press.c_str() + at + 1), uint16_t(1u << button)});
        start = end + 1;
    }
    return true;
}

// The PS1's library sends a DualShock the motor bytes every frame, the small motor's first, and the small motor runs
// while the low bit of its byte is set.
void send_vibration()
{
    if (g_motors && g_controller) {
        g_controller->rumble((g_motors[0] & 1) != 0, g_motors[1]);
    }
}

namespace {
Pointer g_pointer;
bool g_hand_wanted = false, g_hand_shown = false, g_pointer_blank = false;

SDL_Cursor* pointer_image()
{
    static SDL_Cursor* const hand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_POINTER);
    static SDL_Cursor* const arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
    static SDL_Cursor* const blank = [] {
        SDL_Surface* const clear = SDL_CreateSurface(32, 32, SDL_PIXELFORMAT_ARGB8888);
        SDL_FillSurfaceRect(clear, nullptr, 0);
        SDL_Cursor* const cursor = SDL_CreateColorCursor(clear, 0, 0);
        SDL_DestroySurface(clear);
        return cursor;
    }();
    return g_pointer_blank ? blank : g_hand_shown ? hand : arrow;
}
}  // namespace

void blank_pointer(bool blank)
{
    if (blank != g_pointer_blank) {
        g_pointer_blank = blank;
        SDL_SetCursor(pointer_image());
    }
}

void point(float x, float y, bool over)
{
    g_pointer.moved = g_pointer.moved || x != g_pointer.x || y != g_pointer.y || over != g_pointer.over;
    g_pointer.x = x;
    g_pointer.y = y;
    g_pointer.over = over;
}

void click()
{
    g_pointer.clicked = true;
    g_pointer.held = true;
}

void release()
{
    g_pointer.held = false;
}

void click_back()
{
    g_pointer.back = true;
}

void scroll(int notches)
{
    g_pointer.wheel += notches;
}

const Pointer& pointer()
{
    return g_pointer;
}

void want_hand()
{
    g_hand_wanted = true;
}

void pointer_frame_done()
{
    g_pointer.moved = g_pointer.clicked = g_pointer.back = false;
    g_pointer.wheel = 0;
    if (g_hand_wanted != g_hand_shown) {
        g_hand_shown = g_hand_wanted;
        SDL_SetCursor(pointer_image());
    }
    g_hand_wanted = false;
}

}  // namespace game_input

extern "C" {

static uint16_t g_press_next_frame = 0;

int PointerOnArea(int left, int top, int right, int bottom, int hand)
{
    const game_input::Pointer& pointer = game_input::pointer();
    if (game_input::mouse_held() || game_input::pointer_unused() || !pointer.over || pointer.x < float(left) || pointer.x >= float(right) || pointer.y < float(top) ||
        pointer.y >= float(bottom)) {
        return 0;
    }
    if (hand) {
        game_input::want_hand();
    }
    return 1 | (pointer.moved ? 2 : 0) | (pointer.clicked ? 4 : 0);
}

int PointerInUse(void)
{
    return !game_input::mouse_held() && !game_input::pointer_unused();
}

int PointerWentBack(void)
{
    return PointerInUse() && game_input::pointer().back;
}

void PressNextFrame(uint16_t buttons)
{
    g_press_next_frame |= buttons;
}

int PointerWheel(void)
{
    return game_input::pointer().wheel;
}

// The PS1's controller library, for a DualShock in the first port. PadGetState answers PadStateStable (6). PadInfoMode
// answers the top half of the type byte (7 analog, 4 digital) for both modes, which the game reads to go analog.
void PadInitDirect(unsigned char* port0, unsigned char* port1)
{
    g_buffers[0] = port0;
    g_buffers[1] = port1;
}

void PadStartCom(void) {}

int PadGetState(int port)
{
    return port == 0 && g_controller ? 6 : 0;
}

int PadInfoMode(int port, int term, int)
{
    if (port != 0 || !g_controller) {
        return 0;
    }
    const bool analog = g_controller->analog();
    return term == 1 || term == 2 ? (analog ? 7 : 4) : 0;
}

int PadSetMainMode(int port, int offset, int)
{
    if (port == 0 && g_controller) {
        g_controller->set_analog(offset == 1);
    }
    return 1;
}

void PadSetAct(int port, unsigned char* actuators, int)
{
    if (port == 0) {
        g_motors = actuators;
    }
}

int PadSetActAlign(int, unsigned char*)
{
    return 1;
}

// Once a frame before the game decodes its controllers, as the PS1's library fills the buffers during the refresh
void ReadControllers(void)
{
    if (!g_buffers[0]) {
        return;
    }
    input::ControllerState state;
    if (g_controller) {
        // The keyboard confirms and goes back with the text's version's buttons
        static int layout_english = -1;
        if (layout_english != (g_englishVersion != 0)) {
            layout_english = g_englishVersion != 0;
            g_controller->use_game_layout(layout_english != 0);
        }
        const int menu = OpenGameplayMenu();
        const input::Mode mode = PlayerHasControl()    ? input::Mode::kPlaying
                                 : menu == 1           ? input::Mode::kPause
                                 : menu == 2           ? input::Mode::kSubScreen
                                 : SceneCanBeSkipped() ? input::Mode::kScene
                                                       : input::Mode::kMenus;
        input::MousePush mouse;
        if (mode == input::Mode::kPlaying && g_controller->mouse_aims()) {
            mouse = mouse_look::push(g_mouse_x, g_mouse_y, g_controller->mouse_speed(), g_player.action);
        } else {
            mouse_look::clear();
        }
        state = g_controller->read(mode, mouse);
        g_mouse_x = g_mouse_y = 0;
        // The tour plays by itself, so that two builds side by side read the same whichever window has the focus
        if (g_waiting || TourActive()) {
            state = input::ControllerState{0, 0x80, 0x80, 0x80, 0x80, state.analog};
        }
        // A button held through a change between playing and the menus counts once it is let go, so the press that
        // opened a message box doesn't also answer it; directions go on. The same once a control screen took one.
        constexpr uint16_t kDirections = input::kUp | input::kDown | input::kLeft | input::kRight;
        const bool playing = mode == input::Mode::kPlaying;
        if (g_waiting_ended) {
            g_held_over = state.buttons;
            g_waiting_ended = false;
        } else if (playing != (g_mode == input::Mode::kPlaying)) {
            g_held_over = uint16_t(state.buttons & ~g_last_buttons & ~kDirections);
        }
        g_mode = mode;
        g_held_over &= state.buttons;
        state.buttons = uint16_t(state.buttons & ~g_held_over);
        g_last_buttons = state.buttons;
        for (const Press& press : g_presses) {
            if (g_frame >= press.frame && g_frame < press.frame + kPressFrames) {
                state.buttons |= press.buttons;
            }
        }
        state.buttons |= TourButtons();
        if (!g_waiting && !TourActive()) {
            state.buttons |= ui_screens::buttons() | g_press_next_frame;
        }
        g_press_next_frame = 0;
        ++g_frame;
    }
    const std::array<uint8_t, 8> report = state.pad_report();
    std::memcpy(g_buffers[0], report.data(), report.size());
}

// The game's action buttons are the first analog layout's (3, after the digital pad's 0 to 2), which the player's
// controls make while the player controls MegaMan. The demos play their recordings with the game's own layout.
void UsePlayerControls(uint16_t* buttons)
{
    if (g_gameplayState.gameMode != 2) {
        std::copy_n(g_defaultButtons[3], 16, buttons);
    }
}

}  // extern "C"
