#ifndef MML2_BIRDBOT_TRAIN_SCENES_H
#define MML2_BIRDBOT_TRAIN_SCENES_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "state_tables.h"

extern CollisionShape g_birdbotTrainScenesCollisionShape;
extern ActorDataSceneFunc g_birdbotTrainScenesActions[3];
extern ActorDataSceneFunc g_birdbotTrainScenesStates[2];

void Birdbot_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

#endif
