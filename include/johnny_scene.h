#ifndef MML2_JOHNNY_SCENE_H
#define MML2_JOHNNY_SCENE_H

#include "collision_shape.h"
#include "entity.h"
#include "scalar_types.h"
#include "face_animation.h"

extern CollisionShape g_johnnyCollisionShape;
extern FaceAnimation g_johnnyEyeAnimations[];

void Johnny_RunWalkInSteps(Actor *self);
void Johnny_RunCueAnimationSteps(Actor *self);

#endif
