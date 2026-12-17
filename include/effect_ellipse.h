#ifndef MML2_EFFECT_ELLIPSE_H
#define MML2_EFFECT_ELLIPSE_H

#include "scalar_types.h"

typedef struct EllipsePoint {
    int16_t x, y;
} EllipsePoint;

typedef struct EllipseCenter {
    int16_t x, y, z, pad;
} EllipseCenter;

#endif
