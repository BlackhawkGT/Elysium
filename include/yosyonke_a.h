#ifndef MML2_YOSYONKE_A_H
#define MML2_YOSYONKE_A_H

#include "entity_pool_updates.h"
#include "main_disc.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"

extern ActorFunc *g_yosyonkeAActorTypes[];
extern ModelFunc *g_yosyonkeAModelTypes[];
extern SceneObjectFunc g_yosyonkeAObjectTypes[];
extern UnitFunc g_yosyonkeAUnitTypes[];
extern SmallEntityFunc g_yosyonkeASmallTypes[11];
extern SpawnTrigger *g_yosyonkeASpawnTriggers[];
extern GroupSpawn *g_yosyonkeASpawnGroups[];
extern WalkRoutePoint *g_yosyonkeAWalkRoutes[];
extern EventSceneStepFunc g_yosyonkeAEventScenes[];
extern MainDiscSegment g_yosyonkeAVoiceClips[];
extern MainDiscSegment g_yosyonkeAVoiceClipsHigh[];

#endif
