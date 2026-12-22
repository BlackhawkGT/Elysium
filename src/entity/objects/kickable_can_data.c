#include "collision_shape.h"
#include "effect_functions.h"
#include "kickable_can_states.h"
#include "state_tables.h"

/* 0x800F2C64 */
CollisionShape g_kickableCanCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x800F2C70 */
CollisionCylinder g_kickableCanExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};

void KickableCan_Init(Model *self);
void KickableCan_BounceWhenKicked(Model *self);
void KickableCan_ShowLandingMessage(Model *self);

/* 0x800F2C58 */
ModelFunc g_kickableCanStates[] = {
    KickableCan_Init,
    KickableCan_BounceWhenKicked,
    KickableCan_ShowLandingMessage,
};
