#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80106134 */
EntitySpawn g_ninoDefenseGun1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 0, 0 }, -2048, -2176, 1536, 1024 },
};

/* clang-format off */
/* 0x80106148 */
EntitySpawn g_ninoDefenseGun2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 1, 0 }, -2048, -2176, -1536, 1024 },
};
/* clang-format on */
