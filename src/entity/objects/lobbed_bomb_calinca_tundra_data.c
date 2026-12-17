#include "lobbed_bomb_states.h"
#include "state_tables.h"
#include "collision_shape.h"

void LobbedBomb_CalincaTundra_Init(SceneObject *self);
void LobbedBomb_CalincaTundra_FlyUntilHit(SceneObject *self);
void LobbedBomb_CalincaTundra_Explode(SceneObject *self);

/* 0x800FD83C in DAT/ST0E01T.BIN */
SceneObjectFunc g_lobbedBombCalincaTundraStates[] = {
    LobbedBomb_CalincaTundra_Init,
    LobbedBomb_CalincaTundra_FlyUntilHit,
    LobbedBomb_CalincaTundra_Explode,
};

/* 0x800FD848 */
CollisionShape g_lobbedBombLargeCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x800FD854 */
CollisionShape g_lobbedBombSmallCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_lobbed_bomb_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_lobbedBombCalincaTundraStates, sizeof(g_lobbedBombCalincaTundraStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_lobbedBombLargeCollisionShape, sizeof(g_lobbedBombLargeCollisionShape)},
    {"DAT/ST0E01T.BIN", (void *)&g_lobbedBombSmallCollisionShape, sizeof(g_lobbedBombSmallCollisionShape)},
    {"DAT/ST0E02T.BIN", (void *)&g_lobbedBombCalincaTundraStates, sizeof(g_lobbedBombCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_lobbedBombLargeCollisionShape, sizeof(g_lobbedBombLargeCollisionShape)},
    {"DAT/ST0E02T.BIN", (void *)&g_lobbedBombSmallCollisionShape, sizeof(g_lobbedBombSmallCollisionShape)},
    {"DAT/ST0ET.BIN", (void *)&g_lobbedBombCalincaTundraStates, sizeof(g_lobbedBombCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_lobbedBombLargeCollisionShape, sizeof(g_lobbedBombLargeCollisionShape)},
    {"DAT/ST0ET.BIN", (void *)&g_lobbedBombSmallCollisionShape, sizeof(g_lobbedBombSmallCollisionShape)},
    {0},
};
