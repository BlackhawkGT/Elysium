#ifndef MML2_YUNA_AFTER_FORBIDDEN_ISLAND_SCENE_H
#define MML2_YUNA_AFTER_FORBIDDEN_ISLAND_SCENE_H

#include "entity.h"
#include "face_animation.h"
#include "state_tables.h"

extern ActorFunc *g_yunaAfterForbiddenIslandSceneSteps[];
extern FaceAnimation g_yunaAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_yunaAfterForbiddenIslandMouthAnimations[];
extern FaceCue g_yunaAfterForbiddenIslandVariant0Cue1EyeCues[];
extern FaceCue g_yunaAfterForbiddenIslandVariant0Cue1MouthCues[];

void Yuna_AfterForbiddenIsland_RunSceneStep(Actor *self);

#endif
