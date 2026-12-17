#ifndef MML2_ENTITY_SIGHT_LINE_H
#define MML2_ENTITY_SIGHT_LINE_H

#include "collision_shape.h"
#include "struct_copies.h"

extern CollisionShape g_sightCheckBounds;
extern EntityPosition g_sightCheckPrevious;
extern LongVector g_sightCheckStep;

int TestLineOfSight(uint32_t flags, const int16_t *from, const int16_t *to, uint32_t settings);

#endif
