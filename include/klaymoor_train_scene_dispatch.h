#ifndef MML2_KLAYMOOR_TRAIN_SCENE_DISPATCH_H
#define MML2_KLAYMOOR_TRAIN_SCENE_DISPATCH_H
#include "entity.h"
#include "event_scene.h"
extern void (*g_klaymoorTrainScenesStates[2])(Actor *self, void *data, EventScene *scene);
#endif
