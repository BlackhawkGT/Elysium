#ifndef MML2_ROTATING_ICE_BLADE_SHARDS_H
#define MML2_ROTATING_ICE_BLADE_SHARDS_H

#include "scalar_types.h"

typedef struct RotatingIceBladeShardSpot {
    int16_t x, y;
} RotatingIceBladeShardSpot;

extern RotatingIceBladeShardSpot g_rotatingIceBladesShardSpots[6];

#endif
