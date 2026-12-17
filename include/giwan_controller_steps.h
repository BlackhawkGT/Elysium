#ifndef MML2_GIWAN_CONTROLLER_STEPS_H
#define MML2_GIWAN_CONTROLLER_STEPS_H

#include "entity.h"
#include "callbacks_entity.h"
#include "reaverbot_functions.h"

#define GIWAN_NO_DAMAGE 0x40

void Giwan_ScaleParts(Actor *self, int scale);
void Giwan_SpawnChildUnits(Actor *self);
uint32_t Giwan_GetTurnTowardPlayer(Actor *self, uint32_t range);
void Giwan_PickTurnTowardPlayer(Actor *self);

extern ActorFunc g_giwanTrackingModes[3];
extern ActorFunc g_giwanTurnTowardPlayerPhases[7];

#endif
