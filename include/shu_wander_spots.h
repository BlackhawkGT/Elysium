#ifndef MML2_SHU_WANDER_SPOTS_H
#define MML2_SHU_WANDER_SPOTS_H

#include "scalar_types.h"

typedef struct ShuWanderSpot {
    int16_t x;
    int16_t z;
} ShuWanderSpot;

typedef union ShuWanderSpots {
    ShuWanderSpot spots[4];
    int16_t coordinates[8];
} ShuWanderSpots;

extern ShuWanderSpots g_shuWanderSpots;

#endif
