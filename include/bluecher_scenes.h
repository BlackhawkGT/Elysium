#ifndef MML2_BLUECHER_SCENES_H
#define MML2_BLUECHER_SCENES_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "handler_tables.h"
#include "scene_actors.h"
#include "state_tables.h"

extern CollisionShape g_bluecherOpeningPart1CollisionShape;
extern CollisionShape g_bluecherEndingCollisionShape;
extern FaceAnimation g_bluecherOpeningPart1EyeAnimations[];
extern FaceAnimation g_bluecherOpeningPart1MouthAnimations[];
extern FaceAnimation g_bluecherSulphurBottomEyeAnimations[];
extern FaceAnimation g_bluecherSulphurBottomMouthAnimations[];
extern FaceAnimation g_bluecherEndingEyeAnimations[];
extern FaceAnimation g_bluecherEndingMouthAnimations[];
extern SceneActorFunc g_bluecherOpeningPart1Scenes[];
extern ActorSceneFunc g_bluecherOpeningPart2Variants[];
extern ActorFunc *g_bluecherSceneSteps[];
extern ActorSceneFunc g_bluecherAfterGeetzBattleVariants[];
extern Handler g_bluecherSulphurBottomStates[];
extern ActorDataFunc g_bluecherEndingStates[];
extern FaceCue g_bluecherSceneAnimation18To19EyeCues[4];
extern FaceCue g_bluecherSceneAnimation18To19MouthCues[15];
extern FaceCue g_bluecherSceneAnimation3To4EyeCues[3];
extern FaceCue g_bluecherSceneAnimation3To4MouthCues[6];
extern FaceCue g_bluecherSceneAnimation5To7EyeCues[3];
extern FaceCue g_bluecherSceneAnimation5To7MouthCues[8];
extern FaceCue g_bluecherEndingFaceEyeCues[3];
extern FaceCue g_bluecherEndingFaceMouthCues[3];
void Bluecher_SulphurBottom_RunVariant(Actor *self, EventScene *scene);
void Bluecher_Ending_RunStep(Actor *self, void *scene);

#endif
