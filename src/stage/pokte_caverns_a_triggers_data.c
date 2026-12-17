#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80101564 */
FlaggedEntitySpawn g_pokteCavernsABombSchematicChestAmbush[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -512, 1536, 3072, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -512, -512, 3072, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -512, -512, 2048, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -512, 1536, 0, 31 },
};

/* 0x801015DC */
FlaggedEntitySpawn g_pokteCavernsAZennyChestAmbush[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3840, 0, 2304, 1024, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3584, 0, 1536, 3072, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3584, 0, 768, 2048, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 4096, 0, 512, 2048, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 4608, 0, 1792, 1024, 15 },
};
