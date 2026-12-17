#ifndef MML2_CALBANIA_PLAINS_STAGE_H
#define MML2_CALBANIA_PLAINS_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "scalar_types.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_calbaniaPlainsAActorTypes[];
extern ModelFunc *g_calbaniaPlainsAModelTypes[];
extern SceneObjectFunc g_calbaniaPlainsAObjectTypes[];
extern UnitFunc g_calbaniaPlainsAUnitTypes[];
extern SmallEntityFunc g_calbaniaPlainsASmallTypes[];
extern SmallEntityFunc g_calbaniaPlainsASpawnerStates[];
extern SpawnTrigger *g_calbaniaPlainsASpawnTriggers[];
extern GroupSpawn *g_calbaniaPlainsASpawnGroups[];
extern EventSceneStepFunc g_calbaniaPlainsAEventScenes[];
extern uint8_t g_calbaniaPlainsACellZones[];
extern AreaDoor *g_calbaniaPlainsAAreaDoors[];
extern AreaCamera g_calbaniaPlainsAAreaCameras[];
extern MapRenderSettings g_calbaniaPlainsAAreaDrawSettings[];
extern MapTileTextures g_calbaniaPlainsAMapTileTextures;
extern uint32_t g_calbaniaPlainsAAreaFogLevels[];
extern uint32_t *g_calbaniaPlainsABackdrops[];
extern EntitySpawn *g_calbaniaPlainsAAreaEntities[];
extern uint32_t g_calbaniaPlainsAEarlyAutoNavAreas[];
extern uint32_t g_calbaniaPlainsALateAutoNavAreas[];
extern AutoNavMarker g_calbaniaPlainsAEarlyAutoNavExits[];
extern AutoNavMarker g_calbaniaPlainsALateAutoNavExits[];

extern ActorFunc *g_calbaniaPlainsBActorTypes[];
extern ModelFunc *g_calbaniaPlainsBModelTypes[];
extern SceneObjectFunc g_calbaniaPlainsBObjectTypes[];
extern UnitFunc g_calbaniaPlainsBUnitTypes[];
extern SmallEntityFunc g_calbaniaPlainsBSmallTypes[];
extern SmallEntityFunc g_calbaniaPlainsBSpawnerStates[];
extern StageEncounters g_calbaniaPlainsBEncounters;
extern AreaSignal g_calbaniaPlainsBAreaSignals[];
extern EventSceneStepFunc g_calbaniaPlainsBEventScenes[];
extern uint8_t g_calbaniaPlainsBCellZones[];
extern AreaDoor *g_calbaniaPlainsBAreaDoors[];
extern AreaCamera g_calbaniaPlainsBAreaCameras[];
extern MapRenderSettings g_calbaniaPlainsBAreaDrawSettings[];
extern MapTileTextures g_calbaniaPlainsBMapTileTextures;
extern uint32_t g_calbaniaPlainsBAreaFogLevels[];
extern uint32_t *g_calbaniaPlainsBBackdrops[];
extern EntitySpawn *g_calbaniaPlainsBAreaEntities[1];

extern ActorFunc *g_calbaniaPlainsCActorTypes[];
extern ModelFunc *g_calbaniaPlainsCModelTypes[];
extern SceneObjectFunc g_calbaniaPlainsCObjectTypes[];
extern UnitFunc g_calbaniaPlainsCUnitTypes[];
extern SmallEntityFunc g_calbaniaPlainsCSmallTypes[];
extern SpawnTrigger *g_calbaniaPlainsCSpawnTriggers[];
extern GroupSpawn *g_calbaniaPlainsCSpawnGroups[];
extern EventSceneStepFunc g_calbaniaPlainsCEventScenes[];
extern MainDiscSegment g_calbaniaPlainsCVoiceClips[];
extern MainDiscSegment g_calbaniaPlainsCVoiceClipsHigh[];
extern AreaDoor *g_calbaniaPlainsCAreaDoors[];
extern AreaCamera g_calbaniaPlainsCAreaCameras[];
extern MapRenderSettings g_calbaniaPlainsCAreaDrawSettings[];
extern MapTileTextures g_calbaniaPlainsCMapTileTextures;
extern uint32_t g_calbaniaPlainsCAreaFogLevels[];
extern BackgroundLayerSettings **g_calbaniaPlainsCBackgroundLayers[];
extern uint32_t *g_calbaniaPlainsCBackdrops[];
extern EntitySpawn *g_calbaniaPlainsCAreaEntities[];

void DrawMinimapCalbaniaIsland(void);
void PrepareCalbaniaPlainsArea(void);
void PrepareCalbaniaPlainsB_Area(void);
void PrepareCalbaniaPlainsC_Area(void);

#endif
