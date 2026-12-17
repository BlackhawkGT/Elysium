#ifndef MML2_GLYDES_AIRSHIP_H
#define MML2_GLYDES_AIRSHIP_H

#include "scalar_types.h"

typedef struct AirshipDebrisLaunch {
    int16_t xVelocity;
    int16_t yVelocity;
    int16_t zVelocity;
    int16_t heading;
} AirshipDebrisLaunch;

extern int16_t g_glydesAirshipNinoRoofPuffSpots[3][4];
extern AirshipDebrisLaunch g_glydesAirshipNinoRoofDebrisLaunches[4];

#endif
