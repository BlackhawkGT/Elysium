#ifndef MML2_OWNER_TRAIL_H
#define MML2_OWNER_TRAIL_H

#include "scalar_types.h"

typedef struct TrailPoint {
    int16_t x, y, z, w;
} TrailPoint;

typedef struct TrailMark {
    TrailPoint pos[2];
    int16_t timer, cnt;
} TrailMark;

typedef struct OwnerTrail {
    struct EntityBody *owner;
    TrailMark rec[4];
    signed char count, done;
} OwnerTrail;

/* Left edge of each dust frame in the texture page. */
extern uint8_t g_flameTrailDustFrames[8];

#endif
