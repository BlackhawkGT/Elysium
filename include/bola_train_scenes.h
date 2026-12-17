#ifndef MML2_BOLA_TRAIN_SCENES_H
#define MML2_BOLA_TRAIN_SCENES_H

#include "bola_kon.h"
#include "entity.h"
#include "event_scene.h"
#include "state_tables.h"

typedef void (*BolaSceneAction)(Actor *self, BolaSceneData *data, EventScene *scene);

extern BolaSceneAction g_bolaTrainScenesStates[2];

#endif
