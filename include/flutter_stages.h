#ifndef MML2_FLUTTER_STAGES_H
#define MML2_FLUTTER_STAGES_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "gameplay_state.h"
#include "handler_tables.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "main_disc.h"

extern ActorFunc *g_flutterAActorTypes[];
extern ModelFunc *g_flutterAModelTypes[];
extern SceneObjectFunc g_flutterAObjectTypes[];
extern UnitFunc g_flutterAUnitTypes[];
extern SmallEntityFunc g_flutterASmallTypes[];
extern SpawnTrigger *g_flutterASpawnTriggers[];
extern GroupSpawn *g_flutterASpawnGroups[];
extern EventSceneStepFunc g_flutterAEventScenes[];
extern AreaDoor *g_flutterAAreaDoors[];
extern AreaCamera g_flutterAAreaCameras[];
extern MapRenderSettings g_flutterAAreaDrawSettings[];
extern MapTileTextures g_flutterAMapTileTextures;
extern uint32_t g_flutterAFogLevels[];
extern BackgroundLayerSettings **g_flutterABackgroundLayers[];
extern uint32_t *g_flutterABackdrops[];
extern EntitySpawn *g_flutterAAreaEntities[];
extern Handler *g_flutterAAreaScripts[];

extern ActorFunc *g_flutterBActorTypes[];
extern ModelFunc *g_flutterBModelTypes[];
extern SceneObjectFunc g_flutterBObjectTypes[];
extern UnitFunc g_flutterBUnitTypes[];
extern SmallEntityFunc g_flutterBSmallTypes[];
extern SpawnTrigger *g_flutterBSpawnTriggers[];
extern GroupSpawn *g_flutterBSpawnGroups[];
extern EventSceneStepFunc g_flutterBEventScenes[];
extern AreaDoor *g_flutterBAreaDoors[];
extern AreaCamera g_flutterBAreaCameras[];
extern MapRenderSettings g_flutterBAreaDrawSettings[];
extern MapTileTextures g_flutterBMapTileTextures;
extern uint32_t g_flutterBFogLevels[];
extern BackgroundLayerSettings **g_flutterBBackgroundLayers[];
extern uint32_t *g_flutterBBackdrops[];
extern EntitySpawn *g_flutterBAreaEntities[];

extern ActorFunc *g_flutterCActorTypes[];
extern ModelFunc *g_flutterCModelTypes[];
extern SceneObjectFunc g_flutterCObjectTypes[];
extern UnitFunc g_flutterCUnitTypes[];
extern SmallEntityFunc g_flutterCSmallTypes[];
extern SpawnTrigger *g_flutterCSpawnTriggers[];
extern GroupSpawn *g_flutterCSpawnGroups[];
extern EventSceneStepFunc g_flutterCEventScenes[];
extern AreaDoor *g_flutterCAreaDoors[];
extern AreaCamera g_flutterCAreaCameras[];
extern MapRenderSettings g_flutterCAreaDrawSettings[];
extern MapTileTextures g_flutterCMapTileTextures;
extern uint32_t g_flutterCFogLevels[];
extern BackgroundLayerSettings **g_flutterCBackgroundLayers[];
extern uint32_t *g_flutterCBackdrops[];
extern EntitySpawn *g_flutterCAreaEntities[];

extern ActorFunc *g_flutterDActorTypes[];
extern ModelFunc *g_flutterDModelTypes[];
extern SpawnTrigger *g_flutterDSpawnTriggers[];
extern GroupSpawn *g_flutterDSpawnGroups[];
extern EventSceneStepFunc g_flutterDEventScenes[];
extern AreaDoor *g_flutterDAreaDoors[];
extern AreaCamera g_flutterDAreaCameras[];
extern MapRenderSettings g_flutterDAreaDrawSettings[];
extern MapTileTextures g_flutterDMapTileTextures;
extern uint32_t g_flutterDFogLevels[];
extern BackgroundLayerSettings **g_flutterDBackgroundLayers[];
extern uint32_t *g_flutterDBackdrops[];
extern EntitySpawn *g_flutterDAreaEntities[];
extern void (*g_flutterDAreaScripts[])(void);
extern EntitySpawn g_flutterDHangarDropship;

extern ActorFunc *g_flutterEActorTypes[];
extern ModelFunc *g_flutterEModelTypes[];
extern SceneObjectFunc g_flutterEObjectTypes[];
extern UnitFunc g_flutterEUnitTypes[];
extern SmallEntityFunc g_flutterESmallTypes[];
extern SpawnTrigger *g_flutterESpawnTriggers[];
extern GroupSpawn *g_flutterESpawnGroups[];
extern EventSceneStepFunc g_flutterEEventScenes[];
extern MainDiscSegment g_flutterEVoiceClipsHigh[];
extern AreaDoor *g_flutterEAreaDoors[];
extern AreaCamera g_flutterEAreaCameras[];
extern MapRenderSettings g_flutterEAreaDrawSettings[];
extern MapTileTextures g_flutterEMapTileTextures;
extern uint32_t g_flutterEFogLevels[];
extern BackgroundLayerSettings **g_flutterEBackgroundLayers[];
extern uint32_t *g_flutterEBackdrops[];
extern EntitySpawn *g_flutterEAreaEntities[3];
extern StageAreaUpdate g_flutterEAreaScripts[];

extern void (*g_stageEventScene30)(EventScene *scene);

void RunFlutterAState(EventScene *scene);
void ChooseFlutterAAreaByRegion(void);
void PrepareFlutterArea(void);
void PrepareFlutterB_Area(void);
void PrepareFlutterD_Area(void);
void SpawnFlutterDActor(EntitySpawn *placement);
void UpdateFlutterA_StoryFlags(void);
void UpdateFlutterA_Bridge_Story1(StageEventState *state);
void UpdateFlutterA_Deck_Story1(StageEventState *state);

#endif
