#ifndef MML2_ENGURBOT_MOTION_H
#define MML2_ENGURBOT_MOTION_H

#include "entity.h"
#include "fixed_point.h"
#include "scalar_types.h"

signed char DarkEngurbot_IsFloorCellTargetable(Actor *self);
char DarkEngurbot_RollSpawnHorokko(Actor *self);
void DarkEngurbot_ThrowPickupNearPoint(const EntityPosition *position, uint32_t pickupIndex);

#endif
