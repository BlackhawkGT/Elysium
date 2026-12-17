#ifndef MML2_SERVBOT_MOLE_STATES_H
#define MML2_SERVBOT_MOLE_STATES_H
#include "entity.h"
#include "struct_copies.h"
extern void (*g_servbotMoleStates[])(Actor *self);
extern void (*g_servbotMoleSteps[])(Actor *self);
uint32_t ServbotMole_TakeHit(Actor *self);
void ServbotMole_SetHitSphere(Actor *self, int harmless);
#endif
