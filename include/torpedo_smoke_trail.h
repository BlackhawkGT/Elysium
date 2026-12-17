#ifndef MML2_TORPEDO_SMOKE_TRAIL_H
#define MML2_TORPEDO_SMOKE_TRAIL_H

#include "entity.h"
#include "entity_pool_updates.h"

typedef struct TrailOwner {
    EntityBody *owner;
    uint8_t heading[8];
} TrailOwner;

extern uint8_t g_homingTorpedoSmokeTrailFrameColumns[];
extern uint8_t g_homingTorpedoSmokeTrailFrameRows[];
extern ModelFunc g_homingTorpedoSmokeTrailSteps[];

#endif
