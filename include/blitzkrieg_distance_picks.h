#ifndef MML2_BLITZKRIEG_DISTANCE_PICKS_H
#define MML2_BLITZKRIEG_DISTANCE_PICKS_H

#include "scalar_types.h"

typedef struct BlitzkriegDistancePicks {
    uint8_t landing[8];
    uint8_t spot[8];
} BlitzkriegDistancePicks;

extern BlitzkriegDistancePicks g_blitzkriegDistancePicks;

#endif
