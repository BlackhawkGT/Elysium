#ifndef MML2_BIRDBOT_ROOF_STEPS_H
#define MML2_BIRDBOT_ROOF_STEPS_H

#include "entity.h"

extern void (*g_birdbotNinoRoofVariant1Steps[7])(Actor *self);
int Birdbot_NinoRoof_TakeDamage(Actor *self);
void Birdbot_NinoRoof_DieAndSpawnPilot(Actor *self);
uint32_t Birdbot_NinoRoof_MoveWithCollision(Actor *self);
void Birdbot_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_Stage1802_NinoRoofScene_Variant3_Run(Actor *self);

#endif
