#include "collision_shape.h"
#include "effect_functions.h"
#include "founder_statue_states.h"
#include "founder_statue_work.h"
#include "scalar_types.h"
#include "state_tables.h"

void KimotomaFounderStatue_Init(Model *self);
void KimotomaFounderStatue_RideOnCarrier(Model *self);
void KimotomaFounderStatue_BreakIntoSmoke(Model *self);

/* 0x801013D0 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFounderStatueStates[] = {
    KimotomaFounderStatue_Init,
    KimotomaFounderStatue_RideOnCarrier,
    KimotomaFounderStatue_BreakIntoSmoke,
};

/* 0x801013DC */
CollisionShape g_founderStatueCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x801013F0 */
CollisionCylinder g_founderStatueExtraCollisionShapes = {
    0, 0, 0, 16, -64, 64,
};

/* 0x80101804 */
FounderStatueWork *g_founderStatueData = 0;

/* 0x801013E8 */
PaddedShortVector g_founderStatueCarryPoint = { 0, -120, -176, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_kimotoma_founder_statue_data[] = {
    {"DAT/ST3C01T.BIN", &g_founderStatueData, sizeof(g_founderStatueData)},
    {"DAT/ST3CT.BIN", &g_founderStatueData, sizeof(g_founderStatueData)},
    {0},
};
