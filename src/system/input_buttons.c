#include "input_buttons_functions.h"
#include "struct_copies.h"
#include "position_math_functions.h"
#include "controller.h"
#include "game_functions.h"

/* 0x80011D24 */
void UpdateControllerRepeatButton(ControllerState *pad, unsigned mask, int slot)
{
    if (pad->held & mask) {
        if (pad->repeatCounter[slot] < pad->repeatDelay) {
            ++pad->repeatCounter[slot];
        }
        if ((pad->pressed & mask) || pad->repeatCounter[slot] >= pad->repeatDelay) {
            pad->repeat |= mask;
            if (pad->repeatCounter[slot] >= pad->repeatDelay) {
                pad->repeatCounter[slot] -= pad->repeatRate;
            }
            return;
        }
    } else {
        pad->repeatCounter[slot] = 0;
    }
    pad->repeat &= ~mask;
}

/* 0x80011B14 */
void UpdateControllerDoubleTaps(ControllerState *pad)
{
    UpdateControllerDoubleTap(pad, PAD_UP, 0);
    UpdateControllerDoubleTap(pad, PAD_DOWN, 1);
    UpdateControllerDoubleTap(pad, PAD_LEFT, 2);
    UpdateControllerDoubleTap(pad, PAD_RIGHT, 3);
    UpdateControllerDoubleTap(pad, PAD_L1, 4);
    UpdateControllerDoubleTap(pad, PAD_R1, 5);
}

/* 0x80011B90 */
void UpdateControllerDoubleTap(ControllerState *pad, unsigned mask, int slot)
{
    if (!(pad->doubleTapped & mask) && (pad->pressed & mask) == mask) {
        pad->doubleTapTimer[slot] = 0;
        if (!pad->doubleTapState[slot]) {
            pad->doubleTapState[slot] = 1;
            return;
        }
        pad->doubleTapState[slot] = 2;
        pad->doubleTapped |= mask;
        return;
    }
    if (pad->doubleTapState[slot] && (pad->doubleTapState[slot] == 2 || pad->doubleTapTimer[slot]++ > 5)) {
        pad->doubleTapState[slot] = 0;
        pad->doubleTapped &= ~mask;
    }
}

/* Auto-repeat is tracked for every button except Start and Select. */
/* 0x80011C48 */
void UpdateControllerRepeats(ControllerState *pad)
{
    UpdateControllerRepeatButton(pad, PAD_UP, 0);
    UpdateControllerRepeatButton(pad, PAD_DOWN, 1);
    UpdateControllerRepeatButton(pad, PAD_LEFT, 2);
    UpdateControllerRepeatButton(pad, PAD_RIGHT, 3);
    UpdateControllerRepeatButton(pad, PAD_L1, 4);
    UpdateControllerRepeatButton(pad, PAD_R1, 5);
    UpdateControllerRepeatButton(pad, PAD_L2, 6);
    UpdateControllerRepeatButton(pad, PAD_R2, 7);
    UpdateControllerRepeatButton(pad, PAD_TRIANGLE, 8);
    UpdateControllerRepeatButton(pad, PAD_CROSS, 9);
    UpdateControllerRepeatButton(pad, PAD_SQUARE, 10);
    UpdateControllerRepeatButton(pad, PAD_CIRCLE, 11);
}
