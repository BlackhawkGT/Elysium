#ifndef MML2_BLITZKRIEG_CALLS_H
#define MML2_BLITZKRIEG_CALLS_H

#include "scalar_types.h"

struct Actor;

char Blitzkrieg_FindPlayerArea(void);
int Blitzkrieg_MoveTowardTargetPoint(struct Actor *self);
void Blitzkrieg_StepSharedLevel(struct Actor *self);
void Blitzkrieg_ClampSpeed(struct Actor *self);
void Blitzkrieg_SpawnSmokePuffType7(const void *unusedArg, unsigned int *position);
uint32_t Blitzkrieg_PickRandomClearSpot(struct Actor *unusedActor);

#endif
