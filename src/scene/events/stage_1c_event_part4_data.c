#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "stage_1c_spawns.h"
#include "state_tables.h"

/* 0x800F4D7C */
EntitySpawn g_stage1CEventWeatherParticles[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x02, 0, 1, 0, { 6, 8, 3, 8 }, 0, 0, 0, 0 },
};

/* 0x800F4DB8 */
Stage1CEventPart4Entities g_stage1CEventPart4Entities = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x02, 0, 1, 0, { 6, 8, 3, 8 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x5D, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1024, 4976, 2048 },
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x5A, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1024, 4896, 2048 },
};
