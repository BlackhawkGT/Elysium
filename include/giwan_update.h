#ifndef MML2_GIWAN_UPDATE_H
#define MML2_GIWAN_UPDATE_H

#include "callbacks_entity.h"
#include "entity.h"
#include "state_tables.h"

void Giwan_RunCurrentMode(Actor *self);
void Giwan_SetHitShapes(Actor *self);
void Giwan_SmokeWhenHurt(Actor *self);

extern ActorFunc g_giwanStates[5];

#endif
