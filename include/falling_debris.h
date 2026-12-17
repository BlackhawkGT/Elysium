#ifndef MML2_FALLING_DEBRIS_H
#define MML2_FALLING_DEBRIS_H

#include "camera_orbit.h"
#include "entity.h"
#include "libgte.h"

/* A debris piece's texture rectangle, as a corner and a size in texels. */
typedef struct FallingDebrisUV {
    int16_t u;
    int16_t v;
    int16_t w;
    int16_t h;
} FallingDebrisUV;

extern SVECTOR g_fallingDebrisQuads[][4];
extern FallingDebrisUV g_fallingDebrisUVs[];

void UpdateFallingDebris_KimotomaE(Unit *self);

#endif
