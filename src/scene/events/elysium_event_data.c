#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x800FE678 */
EntitySpawn g_elysiumEventEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 64 }, -128, -64, 128, 0 },
};
