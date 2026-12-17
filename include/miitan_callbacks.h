#ifndef MML2_MIITAN_CALLBACKS_H
#define MML2_MIITAN_CALLBACKS_H

#include "entity_pool_updates.h"

extern ModelFunc g_miitanStates[3];
extern ModelFunc g_miitanHuntSteps[5];

void UpdateMiitan(Model *self);
void Miitan_Stop(Model *self);
void Miitan_RunStep(Model *self);
int Miitan_TakeDamage(Model *self);
void Miitan_RemoveLinkedUnits(Model *self);
int Miitan_IsPlayerNear(Model *self);
void Miitan_Explode(Model *self);
void Miitan_ReturnToHoverHeight(Model *self);
void Miitan_LookAround(Model *self);
void Miitan_SpawnChildUnits(Model *self);
uint32_t Miitan_MoveWithCollision(Model *self);

#endif
