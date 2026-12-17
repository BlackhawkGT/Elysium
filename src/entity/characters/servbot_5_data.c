#include "collision_shape.h"
#include "scalar_types.h"

/* 0x800F1EDC */
CollisionShape g_servbotEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1EE8 */
CollisionCylinder g_servbotEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};
