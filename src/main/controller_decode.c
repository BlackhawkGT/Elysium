#include "ps1_libpad.h"
#include "main_controller_poll.h"
#include "runtime_startup.h"
#include "main_controller_decode.h"

uint8_t g_controllerActuatorAlignment[6] = { 0x0, 0x1, 0xff, 0xff, 0xff, 0xff };

/* 0x80011630 */
void DecodeControllerState(void *state, int deviceIndex)
{
    MainControllerDecodeData *pad;
    int connectionState;
    int unsupportedMode;
    int mode;
    int extendedMode;
    signed char x;
    signed char y;
    signed char axis;
    int mask;

    unsupportedMode = 0;
    connectionState = PadGetState(deviceIndex);
    mode = PadInfoMode(deviceIndex, 1, 0);
    extendedMode = PadInfoMode(deviceIndex, 2, 0);
    pad = state;
    /* Terminal types: 4 digital pad, 5 analog joystick, 7 analog controller. */
    if (mode == 5) {
        mode = 7;
    } else if (mode == 4) {
        if (extendedMode == 0) {
            mode = 0;
        }
    } else if (mode != 0) {
        unsupportedMode = mode != 7;
    }
    if (connectionState < 2 || unsupportedMode != 0) {
        if (connectionState == 0 || unsupportedMode != 0) {
            pad->words.modes = 0xffff;
            pad->words.analogModeRequested = 0;
        }
        pad->words.actuatorsAligned = 0;
        pad->words.heldAndPrevious = 0;
        pad->words.pressedAndReleased = 0;
        pad->words.doubleTapAndRepeat = 0;
        pad->words.axes.word = 0;
        return;
    }
    if (pad->words.analogModeRequested == 0) {
        if (extendedMode == 7 || extendedMode == 4) {
            if (extendedMode == 4) {
                if (connectionState == 6 && PadSetMainMode(deviceIndex, 1, 2) != 0) {
                    pad->words.analogModeRequested = 1;
                }
            } else {
                pad->words.analogModeRequested = 1;
            }
        }
        PadSetAct(deviceIndex, pad->object.actuators, 2);
    }
    if (connectionState == 2 || (connectionState == 6 && pad->words.actuatorsAligned == 0 &&
                                 PadSetActAlign(deviceIndex, g_controllerActuatorAlignment) != 0)) {
        pad->words.actuatorsAligned = 1;
    }
    pad->object.type = mode;
    pad->object.extendedType = extendedMode;
    pad->object.previous = pad->object.held;
    pad->object.held = ~*(uint16_t *)&pad->object.raw[2];
    if (pad->object.type == CONTROLLER_TYPE_ANALOG) {
        axis = (signed char)pad->object.raw[4] - 128;
        if (axis < 0 ? -axis >= 127 : axis >= 127) {
            if (axis > 0) {
                axis = 126;
            } else {
                axis = -126;
            }
        }
        pad->object.stickX = axis;
        axis = (signed char)pad->object.raw[5] - 128;
        if (axis < 0 ? -axis >= 127 : axis >= 127) {
            if (axis > 0) {
                axis = 126;
            } else {
                axis = -126;
            }
        }
        pad->object.stickY = axis;
        x = (signed char)pad->object.raw[6] - 128;
        if (x < 0 ? -x >= 127 : x >= 127) {
            if (x > 0) {
                x = 126;
            } else {
                x = -126;
            }
        }
        pad->object.dpadX = x;
        y = (signed char)pad->object.raw[7] - 128;
        if (y < 0 ? -y >= 127 : y >= 127) {
            if (y > 0) {
                y = 126;
            } else {
                y = -126;
            }
        }
        pad->object.dpadY = y;
    } else {
        y = 0;
        x = 0;
    }
    if ((x < 0 ? -x : x) >= 56 || (y < 0 ? -y : y) >= 56) {
        if ((x < 0 ? -x : x) >= 56) {
            pad->object.held &= ~(PAD_LEFT | PAD_RIGHT);
            if (x > 0) {
                pad->object.held |= PAD_RIGHT;
            } else {
                pad->object.held |= PAD_LEFT;
            }
        }
        if ((y < 0 ? -y : y) >= 56) {
            pad->object.held &= ~(PAD_UP | PAD_DOWN);
            if (y > 0) {
                pad->object.held |= PAD_DOWN;
            } else {
                pad->object.held |= PAD_UP;
            }
        }
    } else {
        mask = pad->object.held & (PAD_LEFT | PAD_RIGHT);
        if (mask != 0 && mask != (PAD_LEFT | PAD_RIGHT)) {
            x = mask & PAD_LEFT ? -127 : 127;
        } else {
            x = 0;
        }
        mask = pad->object.held & (PAD_UP | PAD_DOWN);
        if (mask != 0 && mask != (PAD_UP | PAD_DOWN)) {
            y = mask & PAD_UP ? -127 : 127;
        } else {
            y = 0;
        }
        if (pad->object.type != CONTROLLER_TYPE_ANALOG) {
            pad->words.axes.halfwords.sticks = 0;
        }
        pad->object.dpadX = x;
        pad->object.dpadY = y;
    }
    pad->object.pressed = pad->object.held & ~pad->object.previous;
    pad->object.released = pad->object.previous & ~pad->object.held;
    UpdateControllerDoubleTaps(&pad->object);
    UpdateControllerRepeats(&pad->object);
}
