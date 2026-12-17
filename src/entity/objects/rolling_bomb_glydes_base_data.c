#include "object_state_dispatch.h"
#include "collision_shape.h"

void RollingBomb_GlydesBase_Init(SceneObject *self);
void RollingBomb_GlydesBase_MoveUntilHit(SceneObject *self);
void RollingBomb_GlydesBase_Explode(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void RollingBomb_GlydesBase_DropToFloor(SceneObject *self);
void RollingBomb_GlydesBase_RollForward(SceneObject *self);

/* 0x800FA374 */
SceneObjectFunc g_rollingBombGlydesBaseStates[6] = {
    RollingBomb_GlydesBase_Init, RollingBomb_GlydesBase_MoveUntilHit, RollingBomb_GlydesBase_Explode,
    HomingSparkBall_Remove,      RollingBomb_GlydesBase_DropToFloor,  RollingBomb_GlydesBase_RollForward,
};

/* 0x800FA368 */
CollisionShape g_rollingBombCollisionShape = { -50, 50, -50, 50, -50, 50 };
