#ifndef MML2_PLAYER_INPUT_STATE_H
#define MML2_PLAYER_INPUT_STATE_H

#include "scalar_types.h"

typedef struct ControllerReading {
    uint16_t held;
    uint16_t previous;
    uint32_t trig;
    uint32_t doubleTappedAndRepeat;
} ControllerReading;

#define g_digitalControllerReading (*(ControllerReading *)&g_eventController.held)

#include "runtime_startup.h"
#include "controller.h"

#endif
