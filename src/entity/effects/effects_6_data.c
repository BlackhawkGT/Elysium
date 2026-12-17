#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x8010BDF8 */
struct CollisionShape g_crusherShotCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x8010BE04 */
CollisionCylinder g_crusherShotExtraCollisionShapes[1] = {
    { 0, 0, 0, 32, -64, 64 },
};
