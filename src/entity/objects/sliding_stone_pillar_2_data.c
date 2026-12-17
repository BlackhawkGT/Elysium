#include "effect_functions.h"
#include "sliding_stone_pillar_states.h"
#include "state_tables.h"

void SlidingStonePillar_Init(Model *self);
void SlidingStonePillar_SlideBackAndForth(Model *self);

/* 0x80107FA8 */
ModelFunc g_slidingStonePillarStates[] = {
    SlidingStonePillar_Init,
    SlidingStonePillar_SlideBackAndForth,
};
