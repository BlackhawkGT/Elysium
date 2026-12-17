#ifndef MML2_MANDOMANTAL_ROUTE_H
#define MML2_MANDOMANTAL_ROUTE_H

#include "scalar_types.h"

typedef struct MandomantalRoutePoint {
    int16_t x, z;
    signed char mask;
    uint8_t next[3];
} MandomantalRoutePoint;

extern MandomantalRoutePoint g_mandomantalRoutePoints[11];

#endif
