#ifndef MML2_RECOILLESS_BATTERY_STATES_H
#define MML2_RECOILLESS_BATTERY_STATES_H

#include "entity.h"
#include "machines_small.h"

extern void (*g_recoillessBatteryStates[])(Actor *self);
void RecoillessBattery_Init(Actor *self);
void RecoillessBattery_ExplodeAndDropPickups(Actor *self);

#endif
