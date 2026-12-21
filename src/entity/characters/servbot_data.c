#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0D60 */
CollisionCylinder g_servbotThrowerExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800FD540 */
PaddedShortVector g_servbotPerchSpots[2] = {
    { -128, 43, 576, 0 },
    { 0, 320, 576, 0 },
};
