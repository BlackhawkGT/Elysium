#ifndef MML2_SHU_INITIALIZATION_H
#define MML2_SHU_INITIALIZATION_H

#include "collision_shape.h"
#include "face_animation.h"

struct Actor;

void Shu_RunVariantBehavior(struct Actor *self);
extern CollisionShape g_shuCollisionShape;
extern CollisionCylinder g_shuExtraCollisionShapes[];
extern uint8_t g_shuScriptedAnimations[];
extern uint8_t g_shuFreeAnimations[];
extern FaceAnimation g_shuEyeAnimations[];
extern FaceAnimation g_shuMouthAnimations[];

#endif
