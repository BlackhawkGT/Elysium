#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800F9B4C */
EntitySpawn g_stage52EventPlayerGlows[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_UNIT, 0x0E, 0x21, 0, 0, 0, { 0, 16, 16, 16 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_UNIT, 0x0E, 0x21, 0, 0, 0, { 0, 240, 16, 1 }, 0, 0, 0, 0 },
};

/* 0x800F9B9C */
EntitySpawn g_stage52EventScreenWave[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 18, SPAWN_UNIT, 0x0A, 0x0A, 0, 6, 0, { 128, 128, 128, 0 }, 0, 0, 0, 0 },
};
