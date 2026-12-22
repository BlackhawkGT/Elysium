#include "collision_shape.h"
#include "lobbed_bomb_states.h"
#include "state_tables.h"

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
