#ifndef MML2_BIRDBOT_PILOT_SETUP_H
#define MML2_BIRDBOT_PILOT_SETUP_H

#include "entity.h"
#include "collision_shape.h"

extern CollisionShape g_birdbotNinoRoofSceneVariant2CollisionShape;
extern uint8_t g_birdbotNinoRoofSceneVariant2Models[8];
extern uint8_t g_birdbotNinoRoofSceneVariant2Animations[8];
void Birdbot_NinoRoofScene_Variant2_Run(Actor *self);

#endif
