#ifndef MML2_FORMATION_SPAWN_H
#define MML2_FORMATION_SPAWN_H

#include "encounter_geometry.h"
#include "random.h"
#include "world_functions.h"

typedef struct EncounterEnemy {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t pool;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t settings[4];
} EncounterEnemy;

extern uint32_t g_formationPauses[8];

#define spawnSpot (*(FormationSpot *)FAST_MEMORY(0x1F800120))
#define rotatedSpotX ((int16_t)g_encounterOffsets.x.lowHalf)
#define rotatedSpotZ ((int16_t)g_encounterOffsets.z.lowHalf)

#endif
