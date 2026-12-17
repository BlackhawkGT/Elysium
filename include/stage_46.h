#ifndef MML2_STAGE_46_H
#define MML2_STAGE_46_H

#include "callbacks.h"
#include "entity_pool_updates.h"
#include "main_disc.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "trigger_spawner.h"

#define EVENT_SCENE_STAGE46_3C 0x3c

extern ActorFunc *g_stage46ActorTypes[];
extern ModelFunc *g_stage46ModelTypes[];
extern SceneObjectFunc g_stage46ObjectTypes[];
extern UnitFunc g_stage46UnitTypes[];
extern SmallEntityFunc g_stage46SmallTypes[];
extern SpawnTrigger *g_stage46SpawnTriggers[];
extern GroupSpawn *g_stage46SpawnGroups[];
extern EventSceneStepFunc g_stage46EventScenes[];
extern MainDiscSegment g_stage46VoiceClips[];
extern MainDiscSegment g_stage46VoiceClipsHigh[];

#endif
