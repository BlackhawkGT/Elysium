#include "collision_shape.h"
#include "game_functions.h"
#include "small_amistal.h"
#include "state_tables.h"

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

void SmallAmistal_LaunchForward(Model *self);
void SmallAmistal_ScatterSideways(Model *self);
void SmallAmistal_ChasePlayer(Model *self);

/* 0x800FEAD8 in DAT/ST2DT.BIN */
ModelFunc g_smallAmistalSteps[] = {
    SmallAmistal_LaunchForward,
    SmallAmistal_ScatterSideways,
    SmallAmistal_ChasePlayer,
    DoNothing,
};
