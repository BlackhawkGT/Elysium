#ifndef MML2_CONTROLLER_H
#define MML2_CONTROLLER_H

#include "scalar_types.h"

typedef struct ControllerState {
    uint8_t raw[0x24];
    uint8_t type;
    uint8_t extendedType;
    uint8_t _26[2];
    uint16_t held;
    uint16_t previous;
    uint16_t pressed;
    uint16_t released;
    uint16_t doubleTapped;
    uint16_t repeat;
    uint8_t actuators[2];
    uint8_t repeatDelay;
    uint8_t repeatRate;
    signed char stickX;
    signed char stickY;
    signed char dpadX;
    signed char dpadY;
    uint8_t doubleTapState[8];
    uint8_t doubleTapTimer[8];
    uint8_t repeatCounter[12];
    uint8_t _58[8];
} ControllerState;

extern ControllerState g_controller0;
extern ControllerState g_controller1;

#define g_controller0RepeatDelay (g_controller0.repeatDelay)
#define g_controller0RepeatRate (g_controller0.repeatRate)

#define CONTROLLER_TYPE_ANALOG 7

#define PAD_CIRCLE 0x2000
#define PAD_CROSS 0x4000
#define PAD_DOWN 0x0040
#define PAD_L1 0x0400
#define PAD_L2 0x0100
#define PAD_L3 0x0002
#define PAD_LEFT 0x0080
#define PAD_R1 0x0800
#define PAD_R2 0x0200
#define PAD_R3 0x0004
#define PAD_RIGHT 0x0020
#define PAD_SQUARE 0x8000
#define PAD_TRIANGLE 0x1000
#define PAD_UP 0x0010
#define PAD_START 0x0008
#define PAD_SELECT 0x0001

/* The menus confirm and go back with the buttons of the text's version */
#define CONFIRM_BUTTON (g_englishVersion ? PAD_CROSS : PAD_CIRCLE)
#define CANCEL_BUTTON (g_englishVersion ? PAD_TRIANGLE : PAD_CROSS)

#endif
