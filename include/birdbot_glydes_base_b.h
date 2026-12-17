#ifndef MML2_BIRDBOT_GLYDES_BASE_B_H
#define MML2_BIRDBOT_GLYDES_BASE_B_H

#include "collision_shape.h"
#include "entity.h"
#include "state_tables.h"

extern uint8_t g_birdbotGlydesBaseBModels[4];
extern uint8_t g_birdbotGlydesBaseBAnimations[4];
extern CollisionShape g_birdbotGlydesBaseBCollisionShape;
extern ActorFunc g_birdbotGlydesBaseBStates[2];
void Birdbot_GlydesBaseB_Run(Actor *self);

#endif
