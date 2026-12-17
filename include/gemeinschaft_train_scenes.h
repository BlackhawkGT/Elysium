#ifndef MML2_GEMEINSCHAFT_TRAIN_SCENES_H
#define MML2_GEMEINSCHAFT_TRAIN_SCENES_H
#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "scalar_types.h"
extern CollisionShape g_gemeinschaftTrainScenesCollisionShape;
void Gemeinschaft_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);
#endif
