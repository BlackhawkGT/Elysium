#ifndef MML2_SERVBOT_ROUTE_CALLBACKS_H
#define MML2_SERVBOT_ROUTE_CALLBACKS_H

#include "entity.h"

void Servbot_WalkToRoutePoint(Actor *self);
void PickServbotRouteNode(Actor *self);
void Servbot_InitMotion(Actor *self);

extern uint16_t g_servbotWaitTimes[];

#endif
