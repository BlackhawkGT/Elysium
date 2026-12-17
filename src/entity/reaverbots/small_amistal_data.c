#include "small_amistal.h"
#include "state_tables.h"
#include "collision_shape.h"

void SmallAmistal_Init(Model *self);
void SmallAmistal_RunStep(Model *self);
void SmallAmistal_Despawn(Model *self);

/* 0x800FEAC8 in DAT/ST2DT.BIN */
ModelFunc g_smallAmistalStates[] = {
    SmallAmistal_Init,
    SmallAmistal_RunStep,
    SmallAmistal_Explode,
    SmallAmistal_Despawn,
};

/* 0x800FEABC in DAT/ST2DT.BIN */
CollisionShape g_smallAmistalCollisionShape = { -16, 16, -64, 64, -16, 16 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_small_amistal_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_smallAmistalCollisionShape, sizeof(g_smallAmistalCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_smallAmistalStates, sizeof(g_smallAmistalStates)},
    {"DAT/ST2ET.BIN", (void *)&g_smallAmistalCollisionShape, sizeof(g_smallAmistalCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_smallAmistalStates, sizeof(g_smallAmistalStates)},
    {"DAT/ST4FT.BIN", (void *)&g_smallAmistalCollisionShape, sizeof(g_smallAmistalCollisionShape)},
    {"DAT/ST4FT.BIN", (void *)&g_smallAmistalStates, sizeof(g_smallAmistalStates)},
    {"DAT/ST55T.BIN", (void *)&g_smallAmistalCollisionShape, sizeof(g_smallAmistalCollisionShape)},
    {"DAT/ST55T.BIN", (void *)&g_smallAmistalStates, sizeof(g_smallAmistalStates)},
    {0},
};
