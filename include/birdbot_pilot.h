#ifndef MML2_BIRDBOT_PILOT_H
#define MML2_BIRDBOT_PILOT_H

#include "state_tables.h"

extern ActorFunc g_birdbotPilotSteps[];
uint32_t BirdbotPilot_CheckHit(Actor *self);

#endif
