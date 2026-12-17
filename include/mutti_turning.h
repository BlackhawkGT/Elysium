#ifndef MML2_MUTTI_TURNING_H
#define MML2_MUTTI_TURNING_H

#include "entity.h"

int Mutti_TurnTowardFast(Model *self, unsigned target);
int Mutti_TurnTowardSlow(Model *self, unsigned target);
int MoveMuttiTowardTarget(Model *model, const EntityPosition *target, int step, int distance);

#endif
