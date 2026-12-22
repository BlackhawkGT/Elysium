#ifndef MML2_GEETZ_SCENE_H
#define MML2_GEETZ_SCENE_H

#include "entity.h"
#include "face_animation.h"
#include "handler_tables.h"
#include "scene_actors.h"
#include "state_tables.h"

extern ActorFunc g_geetzHumanFormAfterForbiddenIslandStates[3];
extern ActorFunc *g_geetzHumanFormAfterForbiddenIslandSceneSteps[3];
extern Handler g_geetzHumanFormAfterGeetzBattleScripts[1];
extern FaceAnimation g_geetzHumanFormAfterForbiddenIslandEyeAnimations[6];
extern FaceAnimation g_geetzHumanFormAfterForbiddenIslandMouthAnimations[7];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2EyeCues[2];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2MouthCues[2];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5EyeCues[3];
extern FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5MouthCues[17];

void Bluecher_RunSceneStepAndAnimate(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self);

#endif
