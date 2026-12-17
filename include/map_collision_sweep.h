#ifndef MML2_MAP_COLLISION_SWEEP_H
#define MML2_MAP_COLLISION_SWEEP_H

#include "entity.h"
#include "scalar_types.h"

uint32_t SweepBoxAgainstMapCells(EntityPosition *position, EntityPosition *previousPosition, int airborne,
                                 uint32_t collisionGroups);

#endif
