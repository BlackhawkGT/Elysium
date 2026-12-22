#ifndef MML2_YUNA_BODY_H
#define MML2_YUNA_BODY_H
#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "scalar_types.h"
extern CollisionShape g_yunaBodyCollisionShape;
extern CollisionShape g_yunaBodyMotherZoneFCollisionShape;
extern FaceAnimation g_yunaBodyStage52EyeAnimations[];
extern FaceAnimation g_yunaBodyStage52MouthAnimations[];
extern FaceAnimation g_yunaBodyMotherZoneFEyeAnimations[];
extern FaceAnimation g_yunaBodyMotherZoneFMouthAnimations[];

void YunaBody_MotherZoneF_WaitForCue3ToEnd(Actor *self, EventScene *scene);

#endif
