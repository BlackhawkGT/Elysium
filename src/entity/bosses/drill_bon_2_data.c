#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80106B00 */
CollisionShape g_drillBonCollisionShape = { -100, 100, -320, 140, -100, 100 };

/* 0x80106B18 */
CollisionCylinder g_drillBonExtraCollisionShapes[2] = {
    { 0, 0, 0, 240, -240, 240 },
    { 0, 0, 192, 240, -240, 240 },
};
