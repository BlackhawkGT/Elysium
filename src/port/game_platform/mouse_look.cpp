#include "game_platform/mouse_look.h"

#include <cmath>
#include <cstdlib>

namespace mouse_look {

namespace {

// The stick's pushes the game turns by its formula, from its dead zone to the most an analog stick gives
constexpr int kFirstPush = 56, kLastPush = 126;
constexpr int kStandingTurn = 4, kAimMode = 13;

// Tenths of an angle unit still to turn (0) and to look (1)
int g_waiting[2] = {};

uint8_t mouse_byte(Axis axis, int action, int moved)
{
    int& waiting = g_waiting[int(axis)];
    const int wanted = waiting + moved;
    const int steps = std::abs(wanted) / 10;
    int chosen = 0, step = 0;
    for (int p = kFirstPush; p <= kLastPush; ++p) {
        const int s = stick_step(axis, action, p);
        if (s > step && s <= steps) {
            step = s;
            chosen = p;
        }
    }
    if (chosen == 0) {
        waiting = wanted;
        return 0x80;
    }
    // More than the game's fastest is not made up later
    const int left = steps > stick_step(axis, action, kLastPush) ? 0 : std::abs(wanted) - step * 10;
    waiting = wanted < 0 ? -left : left;
    return uint8_t(wanted < 0 ? 0x80 - chosen : 0x80 + chosen);
}

}  // namespace

// The game's formula in TurnPlayerWithStick, softer while he moves, and for the pitch in UpdatePlayerFreeState
int stick_step(Axis axis, int action, int pushed)
{
    // Standing goes over to the standing turn within the game frame
    const bool standing = action == 0 || action == kStandingTurn || action == kAimMode;
    const int shift = axis == Axis::Turn && standing ? 6 : 7;
    return ((pushed - kFirstPush) * (pushed - kFirstPush) >> shift) + 1;
}

input::MousePush push(float moved_x, float moved_y, int speed, int action)
{
    input::MousePush mouse;
    mouse.x = mouse_byte(Axis::Turn, action, int(std::lround(moved_x * float(speed))));
    mouse.y = mouse_byte(Axis::Pitch, action, int(std::lround(moved_y * float(speed))));
    // In aim mode the game reads the left stick in the right one's place (UpdatePlayerInputState)
    mouse.left_stick = action == kAimMode;
    return mouse;
}

void clear()
{
    g_waiting[0] = g_waiting[1] = 0;
}

}  // namespace mouse_look
