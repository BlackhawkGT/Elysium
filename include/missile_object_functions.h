#ifndef MML2_MISSILE_OBJECT_FUNCTIONS_H
#define MML2_MISSILE_OBJECT_FUNCTIONS_H

#include "collision_shape.h"

struct SceneObject;
struct SpinningMissileData;
struct LinkedMissileData;

typedef void (*MissileObjectFunc)(struct SceneObject *self, struct LinkedMissileData *data);

extern CollisionShape g_missileObjectCollisionShape;

void *GetModelPartXZ(void *out, struct SceneObject *object, struct SpinningMissileData *work);

#endif
