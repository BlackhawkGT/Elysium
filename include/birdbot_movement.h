#ifndef MML2_BIRDBOT_MOVEMENT_H
#define MML2_BIRDBOT_MOVEMENT_H

#include "entity.h"
#include "scalar_types.h"

extern uint8_t g_birdbotCryDelays[64];
extern uint8_t g_birdbotVariant1CryDelays[64];
void BirdbotPilot_FallAfterThrow(Actor *self);

extern uint8_t g_birdbotCalincaTundraCryDelays[64];

#endif
