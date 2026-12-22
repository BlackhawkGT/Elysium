#include "collision_shape.h"
#include "effect_functions.h"
#include "scalar_types.h"
#include "sliding_stone_pillar_states.h"
#include "state_tables.h"

/* 0x80107F98 */
CollisionShape g_slidingStonePillarCollisionShape[1] = {
    { -32, 32, -32, 32, -32, 32 },
};

/* 0x80107FA4 */
uint16_t g_slidingStonePillarTriggers[2] = {
    0x5b6,
    0x680,
};

void SlidingStonePillar_Init(Model *self);
void SlidingStonePillar_SlideBackAndForth(Model *self);

/* 0x80107FA8 */
ModelFunc g_slidingStonePillarStates[] = {
    SlidingStonePillar_Init,
    SlidingStonePillar_SlideBackAndForth,
};
