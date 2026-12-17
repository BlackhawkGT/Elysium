#ifndef MML2_PLAYER_PLACEMENT_H
#define MML2_PLAYER_PLACEMENT_H

#include "scalar_types.h"

typedef struct PointAndHeading {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t ang;
} PointAndHeading;

extern signed char g_areaTransitionSceneDirections[8];

void PlacePlayerNearPoint(PointAndHeading point, int sideDistance, int forwardDistance);

#endif
