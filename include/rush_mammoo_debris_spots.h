/* Rush Mammoo drops debris at these 8 map cells (x and z). RushMammoo_Init steps through the z bytes and reads each
   cell's x one byte before its z. */
#ifndef MML2_RUSH_MAMMOO_DEBRIS_SPOTS_H
#define MML2_RUSH_MAMMOO_DEBRIS_SPOTS_H

#include "scalar_types.h"

typedef struct DebrisCellSpot {
    uint8_t x, z;
} DebrisCellSpot;

typedef struct RushMammooDebrisTable {
    DebrisCellSpot spots[8];
} RushMammooDebrisTable;
extern RushMammooDebrisTable g_rushMammooDebrisSpots;

#endif
