#ifndef MML2_BLITZKRIEG_MISSILE_FUNCTIONS_H
#define MML2_BLITZKRIEG_MISSILE_FUNCTIONS_H

#include "collision_shape.h"
#include "scalar_types.h"

extern CollisionShape g_golbeshSprayShotCollisionShape;

struct SceneObject;
int TurnBlitzkriegMissileToward(struct SceneObject *self, int target, int step);

#endif
