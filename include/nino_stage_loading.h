#ifndef MML2_NINO_STAGE_LOADING_H
#define MML2_NINO_STAGE_LOADING_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "area_transition.h"
#include "auto_nav.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "flag_names.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_disc.h"
#include "map_streams.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"

extern ActorFunc *g_ninoRoofActorTypes[];
extern ActorFunc *g_stage1802NinoRoofActorTypes[];
extern AreaCamera g_ninoRoofAreaCameras[];
extern AreaDoor *g_ninoRoofAreaDoors[];
extern MapRenderSettings g_ninoRoofAreaDrawSettings[];
extern EntitySpawn *g_ninoRoofAreaEntities[];
extern uint32_t g_ninoRoofAreaFogLevels[][32];
extern uint32_t g_ninoIslandAutoNavAreas[];
extern AutoNavMarker g_ninoIslandAutoNavExits[];
extern uint32_t *g_ninoRoofBackdrops[];
extern BackgroundLayerSettings **g_ninoRoofBackgroundLayers[];
extern EventSceneStepFunc g_ninoRoofEventScenes[];
extern MapTileTextures g_ninoRoofMapTileTextures;
extern ModelFunc *g_ninoRoofModelTypes[];
extern SceneObjectFunc g_ninoRoofObjectTypes[];
extern SmallEntityFunc g_ninoRoofSmallTypes[];
extern GroupSpawn *g_ninoRoofSpawnGroups[];
extern SpawnTrigger *g_ninoRoofSpawnTriggers[];
extern UnitFunc g_ninoRoofUnitTypes[];
extern MainDiscSegment g_ninoRoofVoiceClips[];
extern MainDiscSegment g_ninoRoofVoiceClipsHigh[];
extern ActorFunc *g_ninoShipDockActorTypes[];
extern AreaCamera g_ninoShipDockAreaCameras[];
extern AreaDoor *g_ninoShipDockAreaDoors[];
extern MapRenderSettings g_ninoShipDockAreaDrawSettings[];
extern EntitySpawn *g_ninoShipDockAreaEntities[3];
extern uint32_t g_ninoShipDockAreaFogLevels[][32];
extern AreaSignal g_ninoShipDockAreaSignals[];
extern uint32_t *g_ninoShipDockBackdrops[];
extern BackgroundLayerSettings **g_ninoShipDockBackgroundLayers[];
extern EventSceneStepFunc g_ninoShipDockEventScenes[];
extern MapTileTextures g_ninoShipDockMapTileTextures;
extern ModelFunc *g_ninoShipDockModelTypes[];
extern SceneObjectFunc g_ninoShipDockObjectTypes[];
extern SmallEntityFunc g_ninoShipDockSmallTypes[];
extern GroupSpawn *g_ninoShipDockSpawnGroups[];
extern SpawnTrigger *g_ninoShipDockSpawnTriggers[];
extern UnitFunc g_ninoShipDockUnitTypes[];
extern MainDiscSegment g_ninoShipDockVoiceClips[];
extern MainDiscSegment g_ninoShipDockVoiceClipsHigh[];
void DrawMinimapNinoIsland(void);
void DrawMapNinoIsland(void);
void PrepareNinoIslandArea(void);
void PrepareNinoShipDockArea(void);

#endif
