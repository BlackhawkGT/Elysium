#ifndef MML2_ENTITY_POOL_CONTROL_H
#define MML2_ENTITY_POOL_CONTROL_H

#include "entity.h"

void SetEntityPoolFlags(void *object, unsigned flags);
void RemoveEntitiesAndShiftRest(unsigned flags, const ShortVector *offset);

#endif
