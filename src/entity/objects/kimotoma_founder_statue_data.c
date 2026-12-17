#include "founder_statue_work.h"
#include "effect_functions.h"
#include "founder_statue_states.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_kimotoma_founder_statue_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_founderStatueCollisionShape, sizeof(g_founderStatueCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_founderStatueData, sizeof(g_founderStatueData)},
    {"DAT/ST3C01T.BIN", (void *)&g_founderStatueExtraCollisionShapes, sizeof(g_founderStatueExtraCollisionShapes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFounderStatueStates, sizeof(g_kimotomaFounderStatueStates)},
    {"DAT/ST3CT.BIN", (void *)&g_founderStatueCollisionShape, sizeof(g_founderStatueCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_founderStatueData, sizeof(g_founderStatueData)},
    {"DAT/ST3CT.BIN", (void *)&g_founderStatueExtraCollisionShapes, sizeof(g_founderStatueExtraCollisionShapes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFounderStatueStates, sizeof(g_kimotomaFounderStatueStates)},
    {0},
};
