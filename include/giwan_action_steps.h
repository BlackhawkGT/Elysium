#ifndef MML2_GIWAN_ACTION_STEPS_H
#define MML2_GIWAN_ACTION_STEPS_H

#include "giwan_controller_steps.h"
#include "giwan_movement.h"

void Giwan_CallUnits(Actor *self);
void Giwan_RecallUnits(Actor *self);
extern uint8_t g_giwanChaseLoopCounts[8];
extern uint8_t g_giwanPauseLoopCounts[8];

#endif
