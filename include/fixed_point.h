#ifndef MML2_FIXED_POINT_H
#define MML2_FIXED_POINT_H

#include "scalar_types.h"

typedef union EntityCoord {
    int32_t value;
    struct {
        uint16_t fraction;
        int16_t units;
    } parts;
} EntityCoord;

#endif
