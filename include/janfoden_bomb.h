#ifndef MML2_JANFODEN_BOMB_H
#define MML2_JANFODEN_BOMB_H

#include "collision_shape.h"
#include "entity.h"
#include "scalar_types.h"

uint32_t JanfodenBomb_MoveWithShadow(SceneObject *self);
extern CollisionShape g_janfodenBombCollisionShapes[4];
extern void (*g_janfodenBombFlightSteps[])(SceneObject *self);

#endif
