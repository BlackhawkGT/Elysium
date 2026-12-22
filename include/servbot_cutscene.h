#ifndef MML2_SERVBOT_CUTSCENE_H
#define MML2_SERVBOT_CUTSCENE_H

#include "entity.h"
#include "event_scene_views.h"
#include "handler_tables.h"
#include "state_tables.h"

extern Handler g_servbotCutsceneStates[3];

void UpdateServbot_Cutscene(Actor *self);
void Servbot_Cutscene_Init(Actor *self);
void Servbot_Cutscene_Variant1Script(Actor *self, EventScene *scene);
void Servbot_AnimateWithRootOffset(Actor *self);

#endif
