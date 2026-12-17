#ifndef MML2_GUN_TURRET_POINTS_H
#define MML2_GUN_TURRET_POINTS_H

#include "struct_copies.h"

/* The gun turret's trail end points and effect spots. */
typedef struct GunTurretPoints {
    PaddedShortVector trailStart;
    PaddedShortVector effectSpots[4];
    PaddedShortVector state2TrailEnd;
    PaddedShortVector trailEnd;
} GunTurretPoints;

extern GunTurretPoints g_gunTurretPoints;

#endif
