#include "calinca_barrier_states.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void CalincaRuinsBarrier_Init(Actor *self);
void CalincaRuinsBarrier_BlockOrVanish(Actor *self);
void ClearCollisionLinksAndRemove(Actor *self);

/* 0x800FE7F0 in DAT/ST2DT.BIN */
ActorFunc g_calincaRuinsBarrierStates[] = {
    CalincaRuinsBarrier_Init,
    CalincaRuinsBarrier_BlockOrVanish,
    ClearCollisionLinksAndRemove,
    ClearCollisionLinksAndRemove,
};

/* 0x800FE7E4 in DAT/ST2DT.BIN */
CollisionShape g_calincaRuinsBarrierCollisionShape = { -256, 256, -512, 0, -256, 256 };

/* 0x800FE800 in DAT/ST2DT.BIN */
uint16_t g_calincaRuinsBarrierHideFlags[2] = {
    0x72,
    0x73,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_calinca_ruins_barrier_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsBarrierCollisionShape, sizeof(g_calincaRuinsBarrierCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsBarrierHideFlags, sizeof(g_calincaRuinsBarrierHideFlags)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsBarrierStates, sizeof(g_calincaRuinsBarrierStates)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsBarrierCollisionShape, sizeof(g_calincaRuinsBarrierCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsBarrierHideFlags, sizeof(g_calincaRuinsBarrierHideFlags)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsBarrierStates, sizeof(g_calincaRuinsBarrierStates)},
    {0},
};
