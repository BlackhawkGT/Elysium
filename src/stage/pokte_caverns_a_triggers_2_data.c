#include "entity_spawn.h"
#include "flag_names.h"
#include "player.h"
#include "state_tables.h"

/* clang-format off */
/* 0x801014D4 */
FlaggedEntitySpawn g_pokteCavernsAMimic[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED },
};
/* clang-format on */

/* 0x801014EC */
FlaggedEntitySpawn g_pokteCavernsAMimicAmbush[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, -1024, 2048, 10 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -768, -512, -512, 3072, 11 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 512, -512, -768, 1024, 12 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 256, -512, 512, 0, 13 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -768, -512, 512, 1024, 14 },
};
