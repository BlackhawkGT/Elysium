#ifndef MML2_SHORT_ENTITY_STATES_H
#define MML2_SHORT_ENTITY_STATES_H

#include "units.h"

void MammooSpawner_Init(SmallEntity *self);
void RemoveUnitAndLinkedModel(Unit *unit, StreamUnitData *data);
void ShowMessageAfterDelay(SmallEntity *trigger);

#endif
