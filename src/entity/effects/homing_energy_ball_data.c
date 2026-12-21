#include "collision_shape.h"
#include "state_tables.h"

void HomingEnergyBall_Init(SceneObject *self);
void HomingEnergyBall_RiseThenHome(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x800FC71C in DAT/ST37T.BIN */
SceneObjectFunc g_homingEnergyBallStates[] = {
    HomingEnergyBall_Init,
    HomingEnergyBall_RiseThenHome,
    HomingSparkBall_Remove,
};

/* 0x800FC710 in DAT/ST37T.BIN */
CollisionShape g_homingEnergyBallCollisionShape = { -8, 8, -8, 8, -8, 8 };
