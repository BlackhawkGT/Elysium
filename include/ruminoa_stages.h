#ifndef MML2_RUMINOA_STAGES_H
#define MML2_RUMINOA_STAGES_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "nino_stage_loading.h"
#include "scene_event_runners.h"
#include "stage_tables.h"

extern ActorFunc *g_ruminoaAActorTypes[];
extern ModelFunc *g_ruminoaAModelTypes[];
extern SceneObjectFunc g_ruminoaAObjectTypes[];
extern UnitFunc g_ruminoaAUnitTypes[];
extern SmallEntityFunc g_ruminoaASmallTypes[];
extern SpawnTrigger *g_ruminoaASpawnTriggers[];
extern GroupSpawn *g_ruminoaASpawnGroups[];
extern EventSceneStepFunc g_ruminoaAEventScenes[];
extern AreaDoor *g_ruminoaAAreaDoors[];
extern AreaCamera g_ruminoaAAreaCameras[];
extern MapRenderSettings g_ruminoaAAreaDrawSettings[];
extern MapTileTextures g_ruminoaAMapTileTextures;
extern uint32_t g_ruminoaAFogLevels[];
extern BackgroundLayerSettings **g_ruminoaABackgroundLayers[];
extern uint32_t *g_ruminoaABackdrops[];
extern EntitySpawn *g_ruminoaAAreaEntities[];

extern ActorFunc *g_ruminoaBActorTypes[];
extern ModelFunc *g_ruminoaBModelTypes[];
extern SpawnTrigger *g_ruminoaBSpawnTriggers[];
extern GroupSpawn *g_ruminoaBSpawnGroups[];
extern EventSceneStepFunc g_ruminoaBEventScenes[];
extern AreaDoor *g_ruminoaBAreaDoors[];
extern AreaCamera g_ruminoaBAreaCameras[];
extern MapRenderSettings g_ruminoaBAreaDrawSettings[];
extern MapTileTextures g_ruminoaBMapTileTextures;
extern uint32_t g_ruminoaBFogLevels[];
extern BackgroundLayerSettings **g_ruminoaBBackgroundLayers[];
extern uint32_t *g_ruminoaBBackdrops[];
extern EntitySpawn *g_ruminoaBAreaEntities[];
extern StageAreaUpdate *g_ruminoaBAreaUpdates[];
extern EntitySpawn g_ruminoaBArea3Pig[1];

void PrepareRuminoaA_Area(void);
void PrepareRuminoaB_Area(void);
void UpdateRuminoaB_MastersRoom_Story10To20(StageEventState *state);

#endif
