#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD4B4 */
CollisionShape g_servbotCalincaTundraCollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x800FD4C0 */
CollisionCylinder g_servbotCalincaTundraExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800FD4D8 */
int32_t g_servbotEyeFrames[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 4, 5, 6, 7,
};

/* 0x800FD550 */
CollisionShape g_servbotCalincaTundraVariant1CollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x800FD55C */
CollisionCylinder g_servbotCalincaTundraVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};
