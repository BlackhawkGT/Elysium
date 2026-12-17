#ifndef MML2_UNDERWATER_BUBBLE_WORK_H
#define MML2_UNDERWATER_BUBBLE_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct PuffPosition {
    int16_t x, y, z, life;
} PuffPosition;

typedef struct PuffMotion {
    EntityRotation angles;
    int16_t size;
} PuffMotion;

typedef struct PuffCloud {
    signed char spawned, alive, lastLifetime, pad;
    PuffPosition positions[8];
    PuffMotion motions[8];
} PuffCloud;

#endif
