#ifndef MML2_NINO_DEFENSE_GUN_TARGETING_H
#define MML2_NINO_DEFENSE_GUN_TARGETING_H

#include "entity.h"
#include "scalar_types.h"

int NinoDefenseGun_PickLiveTarget(Actor *self);
int CollectLiveEntitiesOfType(Actor *self, uint8_t *handles);

#endif
