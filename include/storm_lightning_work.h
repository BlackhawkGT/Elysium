#ifndef MML2_STORM_LIGHTNING_WORK_H
#define MML2_STORM_LIGHTNING_WORK_H

#include "entity.h"

typedef struct StormLightningPoint {
    int16_t x, y, z, life;
} StormLightningPoint;

typedef struct StormLightningWork {
    EntityPositionData position;
    EntityPosition previousPosition;
    int32_t age;
    union {
        StormLightningPoint points[16];
        int16_t pointValues[64];
    } pointStorage;
} StormLightningWork;

#endif
