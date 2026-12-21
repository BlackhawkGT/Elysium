#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SpinningBladeTrap_Init(Model *self);
void SpinningBladeTrap_SlideBackAndForth(Model *self);

/* 0x80105298 in DAT/ST13T.BIN */
ModelFunc g_spinningBladeTrapStates[] = {
    SpinningBladeTrap_Init,
    SpinningBladeTrap_SlideBackAndForth,
};

/* 0x80105288 in DAT/ST13T.BIN */
CollisionShape g_spinningBladeTrapCollisionShape = { -128, 128, -32, 32, -128, 128 };

/* 0x80105294 in DAT/ST13T.BIN */
/* Each variant has a top speed and an acceleration. */
int16_t g_spinningBladeTrapSpeeds[1][2] = {
    { 512, 48 },
};
