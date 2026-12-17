#ifndef MML2_MAP_COLLISION_AHEAD_H
#define MML2_MAP_COLLISION_AHEAD_H

#include "entity.h"

int TestMapMoveAhead(Actor *entity, uint32_t heading, short distance);
int TestMoveAhead(Actor *entity, uint32_t heading, short distance);
uint32_t SweepMapLineAhead(EntityBody *entity, short *from, uint32_t heading, short distance);

#endif
