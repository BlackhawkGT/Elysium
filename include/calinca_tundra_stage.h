#ifndef MML2_CALINCA_TUNDRA_STAGE_H
#define MML2_CALINCA_TUNDRA_STAGE_H

#include "encounters.h"
#include "entity_spawn.h"
#include "stage_event_state.h"
#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_calincaTundraAActorTypes[];
extern ModelFunc *g_calincaTundraAModelTypes[];
extern SceneObjectFunc g_calincaTundraAObjectTypes[];
extern UnitFunc g_calincaTundraAUnitTypes[];
extern SmallEntityFunc g_calincaTundraASmallTypes[];
extern StageEncounters g_calincaTundraAEncounters;
extern AreaSignal g_calincaTundraAAreaSignals[];
extern WalkRoutePoint *g_calincaTundraAWalkRoutes[];
extern EventSceneStepFunc g_calincaTundraAEventScenes[];

extern ActorFunc *g_calincaTundraBActorTypes[];
extern ModelFunc *g_calincaTundraBModelTypes[];
extern SceneObjectFunc g_calincaTundraBObjectTypes[];
extern UnitFunc g_calincaTundraBUnitTypes[];
extern SmallEntityFunc g_calincaTundraBSmallTypes[];
extern StageEncounters g_calincaTundraBEncounters;
extern SpawnTrigger *g_calincaTundraBSpawnTriggers[];
extern GroupSpawn *g_calincaTundraBSpawnGroups[];
extern AreaSignal g_calincaTundraBAreaSignals[];
extern EventSceneStepFunc g_calincaTundraBEventScenes[];
extern MainDiscSegment g_calincaTundraBVoiceClipsHigh[];

void DrawMinimapCalinca(void);
void SwitchEncountersByPlayerX(SmallEntity *spawner);
void PrepareCalincaTundraB_Area(void);

extern uint8_t g_calincaTundraAEncounterPicks[];
extern uint8_t g_calincaTundraBEncounterPicks[];
extern uint8_t g_calincaTundraBEncounterPicks2[];
extern EntitySpawn g_calincaTundraAArea0Story15Entities[2];
extern EntitySpawn g_calincaTundraAArea0LateEntities[1];
uint32_t PlayMissionStart(StageEventState *state, int message);

#define EVENT_SCENE_CALINCA_71 0x71

extern EntitySpawn g_calincaTundraBMissionStartEntities[2];
extern EntitySpawn g_calincaTundraBLateEntities[2];

#endif
