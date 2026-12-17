#include "collision_shape.h"
#include "state_tables.h"

/* 0x800F2C64 */
CollisionShape g_kickableCanCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x800F2C70 */
CollisionCylinder g_kickableCanExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};
