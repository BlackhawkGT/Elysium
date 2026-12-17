#ifndef MML2_GEETZ_FLIGHT_POINTS_H
#define MML2_GEETZ_FLIGHT_POINTS_H
#include "scalar_types.h"
typedef struct FlightRotation {
    short a, b, c, d;
} FlightRotation;
typedef struct GeetzFlightPoint {
    short x, y, z, pad;
    FlightRotation rot;
} GeetzFlightPoint;
extern GeetzFlightPoint g_geetzFlightPoints[2][6];
#endif
