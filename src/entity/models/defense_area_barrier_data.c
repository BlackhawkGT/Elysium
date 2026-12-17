#include "game_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_defense_area_barrier_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaBarrierCollisionShape, sizeof(g_defenseAreaBarrierCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaBarrierStates, sizeof(g_defenseAreaBarrierStates)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaBarrierCollisionShape, sizeof(g_defenseAreaBarrierCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaBarrierStates, sizeof(g_defenseAreaBarrierStates)},
    {0},
};
