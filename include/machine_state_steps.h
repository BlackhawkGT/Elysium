#ifndef MML2_MACHINE_STATE_STEPS_H
#define MML2_MACHINE_STATE_STEPS_H
#include "entity.h"
#include "scalar_types.h"
extern uint8_t g_glydeTochkaStepByVariant[];
extern void (*g_parabolaGunSteps[])(Actor *self);
void GlydeTochka_StopAndResetScale(Actor *self);
void ParabolaGun_Variant1_AnimateOnCue(Actor *self);
void ParabolaGun_Variant1_RiseIntoPlace(Actor *self);
void ParabolaGun_Flinch(Actor *self);
#endif
