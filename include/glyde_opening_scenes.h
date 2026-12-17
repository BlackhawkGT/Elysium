#ifndef MML2_GLYDE_OPENING_SCENES_H
#define MML2_GLYDE_OPENING_SCENES_H

#include "collision_shape.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "scene_actors.h"
#include "state_tables.h"

extern SceneActorFunc g_glydeOpeningPart1Scenes[1];
extern ActorSceneFunc g_glydeOpeningPart2Variants[1];
extern ActorFunc g_glydeAfterForbiddenIslandStates[3];
extern ActorFunc *g_glydeAfterForbiddenIslandSceneSteps[2];
extern CollisionShape g_glydeOpeningPart1CollisionShape;
extern CollisionShape g_glydeOpeningPart2CollisionShape;
extern FaceAnimation g_glydeOpeningPart1EyeAnimations[];
extern FaceAnimation g_glydeOpeningPart1MouthAnimations[];
extern FaceAnimation g_glydeOpeningPart2EyeAnimations[];
extern FaceAnimation g_glydeOpeningPart2MouthAnimations[];
extern FaceAnimation g_glydeAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_glydeAfterForbiddenIslandMouthAnimations[];
extern FaceCue g_glydeSceneAnimation0To1EyeCues[2];
extern FaceCue g_glydeSceneAnimation0To1MouthCues[2];
extern FaceCue g_glydeSceneAnimation2To3EyeCues[4];
extern FaceCue g_glydeSceneAnimation2To3MouthCues[8];
extern FaceCue g_glydeSceneWalkAnimation4EyeCues[2];
extern FaceCue g_glydeSceneWalkAnimation4MouthCues[3];

void Glyde_AfterForbiddenIsland_RunVariantSceneStep(Actor *self);

#endif
