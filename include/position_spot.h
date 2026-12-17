#ifndef MML2_POSITION_SPOT_H
#define MML2_POSITION_SPOT_H

#include "scalar_types.h"

typedef struct PositionSpot {
    int16_t x;
    int16_t y;
    int16_t z;
    union {
        uint16_t extra;
        uint8_t extraLow;
    } extraData;
} PositionSpot;

#endif
