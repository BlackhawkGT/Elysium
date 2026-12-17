#ifndef MML2_TOWNSPERSON_FLOOR_BOUNCE_H
#define MML2_TOWNSPERSON_FLOOR_BOUNCE_H

#include "scalar_types.h"

struct Actor;
int MoveAndBounceOffFloor(struct Actor *self, uint32_t heading);

#endif
