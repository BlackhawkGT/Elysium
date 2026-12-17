#include "rocket.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Rocket_LiftOff(Actor *self);
void Rocket_FlyAndExplode(Actor *self);

/* 0x800F2188 */
ActorFunc g_rocketSteps[] = {
    Rocket_LiftOff,
    Rocket_FlyAndExplode,
};

/* 0x800F2164 */
CollisionShape g_rocketCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F2170 */
CollisionCylinder g_rocketExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F2190 */
int16_t g_rocketRingRadii[20] = {
    0,     2048,  4096,  6144,  8192,  10240, 12288, 14336, 16384, 18432,
    20480, 22528, 24576, 25088, 25600, 26112, 26624, 27136, 27648, 28160,
};
