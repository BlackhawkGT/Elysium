#ifndef MML2_GIWAN_MOVEMENT_H
#define MML2_GIWAN_MOVEMENT_H

#include "callbacks_entity.h"
#include "giwan_sight.h"

#define GIWAN_BLOCKED 0x01
#define GIWAN_HIT_WALL 0x01

void Giwan_CountDownLostSight(Actor *self, int sightRange);
extern ActorFunc g_giwanActionSteps[7];
extern int16_t g_giwanStrikeLines[3][6];

#endif
