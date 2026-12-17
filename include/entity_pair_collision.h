#ifndef MML2_ENTITY_PAIR_COLLISION_H
#define MML2_ENTITY_PAIR_COLLISION_H

#include "entity.h"
#include "map_collision_work.h"
#include "scalar_types.h"

void ResolveCollisionTriangle(EntityBody *entity, EntityPosition *point, EntityPosition *previousPoint,
                              uint32_t partIndex);
uint32_t FindEntityShapeFloor(EntityBody *mover, EntityBody *solid, EntityPosition *org, int mode, uint32_t mask);

uint32_t PushOutOfEntityShapes(EntityBody *solid, EntityPosition *org, EntityPosition *pos, EntityPosition *dst,
                               int mode, uint32_t mask);

void AddEntityMotionToPoint(EntityBody *entity, EntityPosition *a, EntityPosition *b, EntityPosition *c,
                            EntityPosition *out);

uint32_t TestCollisionPair(EntityBody *obstacle, EntityBody *entity, uint32_t partIndex, int mode);

#endif
