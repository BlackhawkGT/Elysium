#ifndef MML2_SERA_LIGHT_TRAIL_WORK_H
#define MML2_SERA_LIGHT_TRAIL_WORK_H

#include "scalar_types.h"

typedef struct SeraLightTrailWork {
    int16_t count;
    int16_t head;
    uint16_t riseSpeed;
    int16_t heading;
    uint32_t drawMode;
    uint32_t colorStep;
    int16_t width;
    int16_t _12;
    int16_t x[16];
    int16_t y[16];
    int16_t z[16];
} SeraLightTrailWork;

#endif
