#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SpinningArmTrap_Init(Actor *self);
void SpinningArmTrap_Spin(Actor *self);

/* 0x80104EEC */
ActorFunc g_spinningArmTrapStates[] = {
    SpinningArmTrap_Init,
    SpinningArmTrap_Spin,
};

/* 0x80104ED8 */
CollisionShape g_spinningArmTrapCollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x80104EE4 */
int16_t g_spinningArmTrapTopSpeeds[4] = {
    64,
    -64,
    64,
    -64,
};
