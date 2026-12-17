#ifndef MML2_JAKKO_STEP_TABLES_H
#define MML2_JAKKO_STEP_TABLES_H

#include "state_tables.h"

extern ActorFunc g_jakkoSwoopInSteps[];
extern ActorFunc g_jakkoRiseSteps[];
extern ActorFunc g_jakkoCircleSteps[];

int Jakko_FollowPlayerHeight(Actor *self);
uint32_t Jakko_ClampAboveFloor(Actor *self, int height);

#endif
