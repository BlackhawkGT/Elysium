#ifndef MML2_HOVER_GUSTAFF_PLACEMENT_H
#define MML2_HOVER_GUSTAFF_PLACEMENT_H

#include "entity.h"
#include "scalar_types.h"

typedef struct HoverGustaffServbotSpot {
    int16_t x;
    int16_t z;
} HoverGustaffServbotSpot;

typedef struct HoverGustaffPlacementData {
    EntityPosition home;
    HoverGustaffServbotSpot servbotSpots[2];
} HoverGustaffPlacementData;

#endif
