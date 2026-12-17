#ifndef MML2_YUNA_STAGE1C_SCENE_H
#define MML2_YUNA_STAGE1C_SCENE_H

#include "entity.h"
#include "scene_actors.h"
#include "face_animation.h"
#include "state_tables.h"

extern ActorFunc *g_yunaBodyStage1CSceneSteps[1];
extern FaceAnimation g_yunaBodyStage1CEyeAnimations[1];
extern FaceAnimation g_yunaBodyStage1CMouthAnimations[2];
extern FaceCue g_yunaBodyStage1CVariant0EyeCues[2];
extern FaceCue g_yunaBodyStage1CVariant0MouthCues[1];

void YunaBody_Stage1C_RunSceneStepAndAnimate(Actor *self);
void StepYunaBodyMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);

#endif
