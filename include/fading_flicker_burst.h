#ifndef MML2_FADING_FLICKER_BURST_H
#define MML2_FADING_FLICKER_BURST_H

#include "entity_pool_updates.h"

typedef struct FadingFlickerBurstWork {
    int32_t size;
    int32_t decay;
} FadingFlickerBurstWork;

#define FADING_FLICKER_BURST_DATA(e) ((FadingFlickerBurstWork *)&(e)->data)

extern UnitFunc g_fadingFlickerBurstStates[];

void UpdateFadingFlickerBurst(Unit *self);
void FadingFlickerBurst_Init(Unit *self);
void DrawFadingFlickerBurst(Unit *self);

#endif
