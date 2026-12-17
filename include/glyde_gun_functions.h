#ifndef MML2_GLYDE_GUN_FUNCTIONS_H
#define MML2_GLYDE_GUN_FUNCTIONS_H
#include "entity.h"
void GlydeMachineGun_StepGunTowardTarget(Actor *self);
int GlydeMachineGun_AddRandomSteer(Actor *self, int angle);
uint32_t GlydeMachineGun_TakeDamage(Actor *self);
extern void (*g_glydeMachineGunStates[])(Actor *self);
extern void (*g_glydeMachineGunSteps[])(Actor *self);
#endif
