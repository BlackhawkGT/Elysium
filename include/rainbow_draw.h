#ifndef MML2_RAINBOW_DRAW_H
#define MML2_RAINBOW_DRAW_H

#include "effect_ellipse.h"

typedef union RainbowPoint {
    uint32_t packed;
    EllipsePoint components;
} RainbowPoint;

#endif
