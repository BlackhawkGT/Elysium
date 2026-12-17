#ifndef MML2_MAIN_CONTROLLER_DECODE_H
#define MML2_MAIN_CONTROLLER_DECODE_H

#include "ps1_libpad.h"
#include "main_controller_poll.h"
#include "runtime_startup.h"
#include "input_buttons_functions.h"

typedef union MainControllerDecodeData {
    ControllerState object;
    struct {
        uint8_t _00[0x24];
        uint16_t modes;
        uint8_t actuatorsAligned;
        uint8_t analogModeRequested;
        uint32_t heldAndPrevious;
        uint32_t pressedAndReleased;
        uint32_t doubleTapAndRepeat;
        uint8_t _34[4];
        union {
            uint32_t word;
            struct {
                uint16_t sticks;
                uint16_t directions;
            } halfwords;
        } axes;
        uint8_t _3C[0x24];
    } words;
} MainControllerDecodeData;

extern uint8_t g_controllerActuatorAlignment[6];

#endif
