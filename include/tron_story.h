#ifndef MML2_TRON_STORY_H
#define MML2_TRON_STORY_H

#include "collision_shape.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "handler_tables.h"
#include "scene_actors.h"
#include "scene_context_calls.h"
#include "state_tables.h"

extern SceneActorFunc g_tronPokteStates[2];
extern SceneActorFunc g_tronPokteActions[15];
extern SceneActorFunc g_tronPokteVariant1States[2];
extern SceneActorFunc g_tronPokteVariant1Actions[12];
extern SceneActorFunc g_tronTrainScenesStates[];
extern SceneActorFunc g_tronTrainScenesActions[];
extern Handler g_tronSulphurBottomStates[3];
extern ActorSceneFunc g_tronSulphurBottomCueScripts[2];
extern ActorDataFunc g_tronEndingStates[3];
extern ActorSceneFunc g_tronEndingSteps[];
extern CollisionShape g_tronPokteCollisionShape;
extern CollisionShape g_tronTrainScenesCollisionShape;
extern CollisionShape g_tronTrainScenesVariant1CollisionShape;
extern CollisionShape g_tronEndingCollisionShape;
extern FaceAnimation g_tronPokteEyeAnimations[];
extern FaceAnimation g_tronPokteMouthAnimations[];
extern FaceAnimation g_tronSulphurBottomEyeAnimations[];
extern FaceAnimation g_tronSulphurBottomMouthAnimations[];
extern FaceAnimation g_tronTrainScenesEyeAnimations[];
extern FaceAnimation g_tronTrainScenesMouthAnimations[];
extern FaceAnimation g_tronTrainScenesVariant1EyeAnimations[];
extern FaceAnimation g_tronTrainScenesVariant1MouthAnimations[];
extern FaceAnimation g_tronEndingEyeAnimations[];
extern FaceAnimation g_tronEndingMouthAnimations[];
extern FaceCue g_tronEndingMotion3EyeCues[2];
extern FaceCue g_tronEndingMotion3MouthCues[2];
extern FaceCue g_tronEndingMotion4EyeCues[2];
extern FaceCue g_tronEndingMotion4MouthCues[3];
extern FaceCue g_tronEndingMotion6EyeCues[2];
extern FaceCue g_tronEndingMotion6MouthCues[3];
extern FaceCue g_tronEndingMotion7EyeCues[2];
extern FaceCue g_tronEndingMotion7MouthCues[5];

void Tron_Pokte_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_Variant1_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_Variant2_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_SulphurBottom_RunVariant(Actor *self, EventScene *scene);
void Tron_Ending_RunStep(Actor *self, void *scene);

#endif
