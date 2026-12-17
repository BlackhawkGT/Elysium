#ifndef MML2_BIRDBOT_DEFENSE_SETUP_H
#define MML2_BIRDBOT_DEFENSE_SETUP_H

#include "entity.h"
#include "collision_shape.h"

extern CollisionShape g_birdbotDefensePlatformCCollisionShape;
extern uint8_t g_birdbotDefensePlatformCModels[8];
extern uint8_t g_birdbotDefensePlatformCAnimations[8];
void Birdbot_DefensePlatformC_RunVariant(Actor *self);

#endif
