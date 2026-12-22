#include "collision_shape.h"
#include "game_functions.h"
#include "state_tables.h"

void DefenseAreaBarrier_Init(Model *self);
void DefenseAreaBarrier_Block(Model *self);

/* 0x80101418 in DAT/ST41T.BIN */
ModelFunc g_defenseAreaBarrierStates[] = {
    DefenseAreaBarrier_Init,
    DefenseAreaBarrier_Block,
    RemoveModelState,
};

/* 0x8010140C in DAT/ST41T.BIN */
CollisionShape g_defenseAreaBarrierCollisionShape[1] = {
    { -32, 32, -64, 0, -32, 32 },
};
