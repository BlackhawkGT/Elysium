#ifndef MML2_WALK_ROUTES_H
#define MML2_WALK_ROUTES_H

#include "scalar_types.h"

typedef struct WalkRoutePoint {
    signed char next[4];
    int16_t x;
    int16_t z;
} WalkRoutePoint;

#endif
