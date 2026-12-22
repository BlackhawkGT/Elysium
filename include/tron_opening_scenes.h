#ifndef MML2_TRON_OPENING_SCENES_H
#define MML2_TRON_OPENING_SCENES_H

#include "collision_shape.h"
#include "face_animation.h"
#include "scene_actors.h"
#include "state_tables.h"

extern SceneActorFunc g_tronOpeningPart1Scenes[1];
extern ActorSceneFunc g_tronOpeningPart2Variants[1];
extern ActorSceneFunc g_tronSulphurBottomSceneVariants[2];
extern ActorFunc g_tronAfterForbiddenIslandStates[3];
extern ActorFunc *g_tronAfterForbiddenIslandSceneSteps[3];
extern CollisionShape g_tronOpeningPart1CollisionShape;
extern FaceAnimation g_tronOpeningPart1EyeAnimations[];
extern FaceAnimation g_tronOpeningPart1MouthAnimations[];
extern FaceAnimation g_bluecherInitSceneActorEyeAnimations[];
extern FaceAnimation g_bluecherInitSceneActorMouthAnimations[];
extern FaceCue g_tronSceneAnimation5To7EyeCues[5];
extern FaceCue g_tronSceneAnimation5To7MouthCues[9];
extern FaceCue g_tronSceneAnimation9To10EyeCues[3];
extern FaceCue g_tronSceneAnimation9To10MouthCues[3];

void Tron_AfterForbiddenIsland_RunVariantSceneStep(Actor *self);

#endif
