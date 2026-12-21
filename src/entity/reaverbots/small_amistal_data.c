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
