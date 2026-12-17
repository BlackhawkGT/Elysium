#ifndef MML2_YUNA_SULPHUR_SCENE_H
#define MML2_YUNA_SULPHUR_SCENE_H

#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"

extern FaceAnimation g_yunaEyeAnimations[];
extern FaceAnimation g_yunaMouthAnimations[];

void Yuna_PickSceneMotion(Actor *self, EventScene *scene);

#endif
