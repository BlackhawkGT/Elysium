#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80102DD4 */
EntitySpawn g_calincaRuinsCArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6C, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -256, 1024, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x4A, 0, 1, 0, { 0, 0, 0, 0 }, 3297, -256, 984, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x4A, 0, 1, 0, { 1, 0, 0, 0 }, 967, -256, 1970, 23 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x4A, 0, 1, 0, { 2, 0, 0, 0 }, 607, -256, 348, 2739 },
};
