#include "game_functions.h"
#include "struct_copies.h"
#include "scalar_types.h"
#include "angles.h"

extern int16_t rcossin_tbl[];
#define g_sinCosPairs ((int16_t(*)[2])rcossin_tbl)

/* 0x800417A8 */
void MoveEntityLocal(EntityBody *entity, int localX, int localY, int localZ)
{
    LongVector move;
    RotateVectorY(&move, entity->rotation.heading, localX, localY, localZ);
    entity->position.components.x.value += move.x;
    entity->position.components.y.value += move.y;
    entity->position.components.z.value += move.z;
}

/* 0x800418FC */
void MoveEntityByRotation(EntityBody *entity, int localX, int localY, int localZ)
{
    LongVector move;
    move = RotateVectorYXZ(&entity->rotation, localX, localY, localZ);
    entity->position.components.x.value += move.x;
    entity->position.components.y.value += move.y;
    entity->position.components.z.value += move.z;
}

/* 0x800425F8 */
LongVector BuildScaledAngleVector(int angle, int scale)
{
    LongVector vector;
    angle += ANGLE_180;
    vector.y = 0;
    vector.z = (int32_t)((uint32_t)g_sinCosPairs[angle & ANGLE_MASK][1] * (uint32_t)scale);
    vector.x = (int32_t)((uint32_t)g_sinCosPairs[angle & ANGLE_MASK][0] * (uint32_t)scale);
    return vector;
}
