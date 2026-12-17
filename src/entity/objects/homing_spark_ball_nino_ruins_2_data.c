#include "state_tables.h"

void HomingSparkBall_NinoRuins_Init(SceneObject *self);
void HomingSparkBall_NinoRuins_HomeOnPlayer(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x800FE460 */
SceneObjectFunc g_homingSparkBallNinoRuinsStates[] = {
    HomingSparkBall_NinoRuins_Init,
    HomingSparkBall_NinoRuins_HomeOnPlayer,
    HomingSparkBall_Remove,
};
