#ifndef MML2_COLLISION_FUNCTIONS_H
#define MML2_COLLISION_FUNCTIONS_H

#include "entity.h"
#include "scalar_types.h"

void SetCollisionOffset(uint32_t *shift);
int ResolveEntityMapCollision(EntityBody *entity, uint32_t collisionGroups);

#endif
