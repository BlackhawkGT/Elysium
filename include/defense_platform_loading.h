#ifndef MML2_DEFENSE_PLATFORM_LOADING_H
#define MML2_DEFENSE_PLATFORM_LOADING_H

#include "entity_pool_updates.h"
#include "flutter_stages.h"
#include "nino_stage_loading.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "main_disc.h"

extern ActorFunc *g_defensePlatformCActorTypes[];
extern ModelFunc *g_defensePlatformCModelTypes[];
extern SceneObjectFunc g_defensePlatformCObjectTypes[];
extern UnitFunc g_defensePlatformCUnitTypes[];
extern SmallEntityFunc g_defensePlatformCSmallTypes[];
extern SpawnTrigger *g_defensePlatformCSpawnTriggers[];
extern GroupSpawn *g_defensePlatformCSpawnGroups[];
extern WalkRoutePoint *g_defensePlatformCWalkRoutes[];
extern EventSceneStepFunc g_defensePlatformCEventScenes[];
extern MainDiscSegment g_defensePlatformCVoiceClips[];
extern MainDiscSegment g_defensePlatformCVoiceClipsHigh[];

void RunDefensePlatformCState(EventScene *scene);

#endif
