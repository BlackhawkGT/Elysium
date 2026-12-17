#ifndef MML2_TEISEL_TRAIN_SCENES_H
#define MML2_TEISEL_TRAIN_SCENES_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "state_tables.h"
#include "scene_context_calls.h"

extern CollisionShape g_teiselTrainScenesCollisionShape;
extern FaceAnimation g_teiselTrainScenesEyeAnimations[];
extern FaceAnimation g_teiselTrainScenesMouthAnimations[];
extern CollisionShape g_teiselTrainScenesVariant1CollisionShape;
extern FaceAnimation g_teiselTrainScenesVariant1EyeAnimations[1];
extern FaceAnimation g_teiselTrainScenesVariant1MouthAnimations[3];
extern ActorDataSceneFunc g_teiselTrainScenesActions[];
extern ActorDataSceneFunc g_teiselTrainScenesStates[2];

void Teisel_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant1_RunAction(Actor *self, void *track, EventScene *scene);
void Teisel_RunQueuedAction(Actor *self, void *track, EventScene *scene);

#endif
