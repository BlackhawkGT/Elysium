#ifndef MML2_GEMEINSCHAFT_GLYDE_CAR_SHOT_H
#define MML2_GEMEINSCHAFT_GLYDE_CAR_SHOT_H

#include "collision_shape.h"
#include "entity.h"
#include "hit_record.h"
#include "scalar_types.h"

extern CollisionShape g_missileCollisionShape;

uint32_t GemeinschaftGlydeCarShot_LaunchMissile(SceneObject *self, HitRecord *hit);
uint32_t GemeinschaftGlydeCarShot_FlyMissile(SceneObject *self, HitRecord *hit);

#endif
