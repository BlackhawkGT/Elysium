#ifndef MML2_GROUND_IMPACT_RING_H
#define MML2_GROUND_IMPACT_RING_H

#include "collision_shape.h"
#include "scalar_types.h"

struct Unit;
extern CollisionShape g_groundImpactRingFloorTestShape;
void DrawGroundImpactRing(struct Unit *self, uint16_t *frame);

#endif
