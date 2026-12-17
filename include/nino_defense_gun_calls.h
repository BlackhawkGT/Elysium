#ifndef MML2_NINO_DEFENSE_GUN_CALLS_H
#define MML2_NINO_DEFENSE_GUN_CALLS_H

#include "scalar_types.h"

struct Actor;
int NinoDefenseGun_FindNearbyFacingEntity(struct Actor *self, uint32_t range, uint32_t angleRange);

#endif
