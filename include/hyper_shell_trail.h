#ifndef MML2_HYPER_SHELL_TRAIL_H
#define MML2_HYPER_SHELL_TRAIL_H

#include "scalar_types.h"

typedef struct TrailPosition {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t t;
} TrailPosition;

typedef struct HyperShellTrail {
    int16_t count;
    int16_t head;
    TrailPosition pt[8];
} HyperShellTrail;

#endif
