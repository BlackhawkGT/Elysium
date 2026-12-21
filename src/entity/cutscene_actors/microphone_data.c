#include "collision_shape.h"
#include "state_tables.h"

/* 0x800F150C */
CollisionShape g_microphoneStage02CollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F61A4 */
CollisionShape g_microphoneStage03CollisionShape[1] = {
    { -8, 8, -32, 16, -8, 8 },
};
