#ifndef MML2_ENGURBOT_MOTION_H
#define MML2_ENGURBOT_MOTION_H

#include "entity.h"
#include "fixed_point.h"
#include "scalar_types.h"

signed char Engurbot_IsFloorCellTargetable(Actor *self);
char Engurbot_RollSpawnHorokko(Actor *self);
void Engurbot_SpawnEffectAroundPoint(const EntityPosition *position, uint32_t pickupIndex);

#endif
