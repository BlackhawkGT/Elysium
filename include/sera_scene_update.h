#ifndef MML2_SERA_SCENE_UPDATE_H
#define MML2_SERA_SCENE_UPDATE_H

#include "entity.h"
#include "event_scene.h"
#include "state_tables.h"

extern ActorSceneFunc g_seraFirstFormCutsceneActors[1];
extern ActorSceneFunc g_seraFirstFormVariant2Scenes[1];

void SeraFirstForm_ActInCutscene(Actor *self, EventScene *scene);
void UpdateSeraFirstForm_Variant1(Actor *self);

#endif
