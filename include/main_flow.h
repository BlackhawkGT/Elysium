#ifndef MML2_MAIN_FLOW_H
#define MML2_MAIN_FLOW_H

#include "scalar_types.h"

typedef struct MainFlowState {
    uint8_t state;
    signed char phase;
    uint16_t gameOverFromEvent; /* 1 when an event scene ends in a game over, 0 after a defeat; nothing reads it */
    int16_t brightness;
    int16_t timer;
    int16_t cardRetries;
    uint16_t _0A;
} MainFlowState;

#endif
