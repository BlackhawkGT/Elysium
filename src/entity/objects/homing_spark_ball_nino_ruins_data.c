#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FE454 in DAT/ST38T.BIN */
CollisionShape g_homingSparkBallCollisionShape = { -8, 8, -8, 8, -8, 8 };

void HomingSparkBall_NinoRuins_Init(SceneObject *self);
void HomingSparkBall_NinoRuins_HomeOnPlayer(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x800FE460 */
SceneObjectFunc g_homingSparkBallNinoRuinsStates[] = {
    HomingSparkBall_NinoRuins_Init,
    HomingSparkBall_NinoRuins_HomeOnPlayer,
    HomingSparkBall_Remove,
};
