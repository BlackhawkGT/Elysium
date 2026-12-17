#ifndef MML2_SERA_LIGHT_TRAIL_SPAWNS_H
#define MML2_SERA_LIGHT_TRAIL_SPAWNS_H
#include "scalar_types.h"
typedef struct SeraLightTrailSpawn {
    signed char time;
    uint8_t setting2, setting3, setting4;
} SeraLightTrailSpawn;
extern SeraLightTrailSpawn g_seraLightTrailSpawns[18];
#define SERA_LIGHT_TRAIL_SPAWN(offset) (*(SeraLightTrailSpawn *)((uint8_t *)g_seraLightTrailSpawns + (offset)))
#endif
