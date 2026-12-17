#ifndef MML2_MUTTI_GUN_COLLISION_TABLES_H
#define MML2_MUTTI_GUN_COLLISION_TABLES_H

#include "scalar_types.h"

typedef struct MuttiGunSpot {
    int16_t x, y, z, heading;
} MuttiGunSpot;
extern MuttiGunSpot g_muttiGunCollisionTables[6];

#endif
