#ifndef MML2_ELECTRIC_ARC_H
#define MML2_ELECTRIC_ARC_H

#include "screen_fade_tasks.h"

/* A screen point that GPU packets take as one word. */
typedef union PackedScreenPoint {
    ScreenPoint point;
    uint32_t word;
} PackedScreenPoint;

typedef struct ElectricArcPoints {
    ScreenPoint base;
    PackedScreenPoint points[4];
    PackedScreenPoint center;
} ElectricArcPoints;

#endif
