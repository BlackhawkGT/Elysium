#ifndef MML2_COLLISION_ANGLES_H
#define MML2_COLLISION_ANGLES_H

#include "entity.h"
#include "scalar_types.h"

uint32_t ReflectHeadingOnCollision(EntityRotation *angles, uint32_t hitSides);
uint32_t ReflectAnglesBySideFlags(EntityRotation *angles, uint32_t hitSides);

#endif
