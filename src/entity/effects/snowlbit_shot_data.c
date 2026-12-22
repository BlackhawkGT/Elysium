#include "collision_shape.h"
#include "state_tables.h"

void SnowlbitShot_Init(SceneObject *self);
void SnowlbitShot_RunFlightStep(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void SnowlbitShot_FollowParentPart(SceneObject *self);
void SnowlbitShot_SpinAndFly(SceneObject *self);

/* 0x800F2EBC in DAT/ST11T.BIN */
SceneObjectFunc g_snowlbitShotStates[3] = {
    SnowlbitShot_Init,
    SnowlbitShot_RunFlightStep,
    HomingSparkBall_Remove,
};

/* 0x800F2EC8 in DAT/ST11T.BIN */
SceneObjectFunc g_snowlbitShotFlightSteps[2] = {
    SnowlbitShot_FollowParentPart,
    SnowlbitShot_SpinAndFly,
};

/* 0x800F9F6C in DAT/ST1001T.BIN */
CollisionShape g_snowlbitShotCollisionShape = { -96, 96, -64, 0, -96, 96 };
