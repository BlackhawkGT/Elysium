#pragma once
// The mouse turns MegaMan and looks up and down by whole steps of the game's own stick formula

#include "input/controller.h"

namespace mouse_look {

enum class Axis { Turn, Pitch };

// The angle units (4096 a turn) the game turns or looks by in a game frame with the stick pushed 56 to 126, in this
// player action
int stick_step(Axis axis, int action, int pushed);

// The stick bytes for the mouse's counts of this game frame at a speed of angle units for 10 counts. What is less
// than a step waits for the next game frame.
input::MousePush push(float moved_x, float moved_y, int speed, int action);
// Forgets what waits, as when the player stops controlling MegaMan
void clear();

}  // namespace mouse_look
