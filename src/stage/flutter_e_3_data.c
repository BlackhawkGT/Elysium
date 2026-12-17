#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800EF3BC */
EntitySpawn g_flutterEKitchenData[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x0A, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 168, 0, 144, 2048 },
};

/* clang-format off */
/* 0x800EF3D0 */
EntitySpawn g_flutterEUnusedKitchenDialogueTrigger[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { MESSAGE_FLUTTER_E_FIRE_EXTINGUISHER_ASK, 0, 1, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */
