#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800F9AC0 */
EntitySpawn g_stage52EventPulsingGlowDisk[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_UNIT, 0x0E, 0x21, 0, 7, 0, { 32, 24, 0, 0 }, 128, -144, 46, 0 },
};

/* 0x800F9AD4 */
EntitySpawn g_stage52EventTrailingRibbon[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_UNIT, 0x0A, 0x21, 0, 4, 0, { 0, 0, 0, 64 }, 128, -144, 46, 0 },
};

/* 0x800F9B88 */
EntitySpawn g_stage52EventGlowOnEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_UNIT, 0x0E, 0x21, 0, 1, 0, { 0, 18, 8, 1 }, 0, 0, 0, 0 },
};
