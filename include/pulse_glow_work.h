#ifndef MML2_PULSE_GLOW_WORK_H
#define MML2_PULSE_GLOW_WORK_H

#include "scalar_types.h"

typedef struct PulseGlowWork {
    uint16_t age;
    uint16_t size;
    uint16_t lastCue;
} PulseGlowWork;

#define PULSE_GLOW_DATA(e) ((PulseGlowWork *)&(e)->data)

extern PulseGlowWork *g_sparkingGlowData;
extern PulseGlowWork *g_growingPulseGlowData;

#endif
