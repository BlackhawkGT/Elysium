#include "game_functions.h"
#include "object_state_dispatch.h"
#include "state_tables.h"

void DrillBonBomb_Init(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x801070A4 */
SceneObjectFunc g_drillBonBombStates[] = {
    DrillBonBomb_Init,
    DrillBonBomb_FallUntilImpact,
    HomingSparkBall_Remove,
};

/* 0x8010708C */
CollisionShape g_drillBonBombCollisionShape[2] = {
    { -64, 64, -64, 64, -64, 64 },
    { 0, 0, 0, 200, -200, 200 },
};
