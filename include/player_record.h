#ifndef MML2_PLAYER_RECORD_H
#define MML2_PLAYER_RECORD_H

#include "scalar_types.h"

typedef union PlayerBodyPoint {
    struct {
        int16_t a, b, c, d;
    } values;
    struct {
        int16_t x, y, z, pad;
    } coordinates;
    struct {
        uint32_t xy;
        uint16_t z, pad;
    } packed;
} PlayerBodyPoint;

#endif
