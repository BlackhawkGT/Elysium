#ifndef MML2_BIRDBOT_DOCK_SCENE_H
#define MML2_BIRDBOT_DOCK_SCENE_H

#include "entity.h"
#include "birdbot.h"
#include "collision_shape.h"
#include "state_tables.h"

extern ActorFunc g_birdbotFlyingShipDockSceneStates[2];
extern uint8_t g_birdbotFlyingShipDockSceneModels[8];
extern uint8_t g_birdbotFlyingShipDockSceneAnimations[8];
extern CollisionShape g_birdbotFlyingShipDockSceneCollisionShape;
void Birdbot_ShowSecondBlinkPart(Actor *self, BirdbotData *data);
void Birdbot_FlyingShipDockScene_Run(Actor *self);

#endif
