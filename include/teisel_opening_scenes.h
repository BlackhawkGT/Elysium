#ifndef MML2_TEISEL_OPENING_SCENES_H
#define MML2_TEISEL_OPENING_SCENES_H

#include "collision_shape.h"
#include "face_animation.h"
#include "scene_actors.h"
#include "state_tables.h"

extern SceneActorFunc g_teiselOpeningPart1Scenes[1];
extern ActorSceneFunc g_teiselOpeningPart2Variants[1];
extern ActorSceneFunc g_teiselSulphurBottomSceneVariants[2];
extern ActorFunc g_teiselAfterForbiddenIslandStates[3];
extern ActorFunc *g_teiselAfterForbiddenIslandSceneSteps[3];
extern CollisionShape g_teiselTalkingCollisionShape;
extern FaceAnimation g_teiselRunTalkingSceneFromAnimation0EyeAnimations[];
extern FaceAnimation g_teiselRunTalkingSceneFromAnimation0MouthAnimations[];
extern FaceCue g_teiselSceneAnimation7To8EyeCues[2];
extern FaceCue g_teiselSceneAnimation7To8MouthCues[4];
extern FaceCue g_teiselSceneAnimation15To16EyeCues[3];
extern FaceCue g_teiselSceneAnimation15To16MouthCues[3];
extern FaceCue g_teiselSceneAnimation18EyeCues[2];
extern FaceCue g_teiselSceneAnimation18MouthCues[6];
extern FaceCue g_teiselSceneAnimationFrom4EyeCues[5];
extern FaceCue g_teiselSceneAnimationFrom4MouthCues[7];

void Teisel_AfterForbiddenIsland_RunVariantSceneStep(Actor *self);

#endif
