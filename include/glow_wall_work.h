#ifndef MML2_GLOW_WALL_WORK_H
#define MML2_GLOW_WALL_WORK_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct GlowWallWork {
    HitRecord hit;
    uint8_t _08[8];
    int16_t brightnessPhase, wavePhase, timeLeft;
    uint8_t reservedTail[78];
    uint32_t clearEnd;
} GlowWallWork;

/* One glow wall variant. It is a stack of layers, each a strip of quads. */
typedef struct GlowWallShape {
    uint8_t layerCount;
    int16_t width; /* hit capsule radius times 4 */
    int16_t length;
    int16_t layerStep; /* height between layers */
} GlowWallShape;

extern GlowWallShape g_glowWallShapes[];

#endif
