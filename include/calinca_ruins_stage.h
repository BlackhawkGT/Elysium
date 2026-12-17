#ifndef MML2_CALINCA_RUINS_STAGE_H
#define MML2_CALINCA_RUINS_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "scalar_types.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"
#include "handler_tables.h"

extern ActorFunc *g_calincaRuinsAActorTypes[];
extern ModelFunc *g_calincaRuinsAModelTypes[];
extern SceneObjectFunc g_calincaRuinsAObjectTypes[];
extern UnitFunc g_calincaRuinsAUnitTypes[];
extern Handler g_calincaRuinsASmallTypes[];
extern SpawnTrigger *g_calincaRuinsASpawnTriggers[];
extern GroupSpawn *g_calincaRuinsASpawnGroups[];
extern AreaSignal g_calincaRuinsAAreaSignals[];
extern StagePaletteFade g_calincaRuinsAPaletteFades[];
extern EventSceneStepFunc g_calincaRuinsAEventScenes[];
extern MainDiscSegment g_calincaRuinsAVoiceClipsHigh[];
extern AreaDoor *g_calincaRuinsAAreaDoors[];
extern AreaCamera g_calincaRuinsAAreaCameras[];
extern MapRenderSettings g_calincaRuinsAAreaDrawSettings[];
extern MapTileTextures g_calincaRuinsAMapTileTextures;
extern uint32_t g_calincaRuinsAAreaFogLevels[];
extern BackgroundLayerSettings **g_calincaRuinsABackgroundLayers[];
extern uint32_t *g_calincaRuinsABackdrops[];
extern EntitySpawn *g_calincaRuinsAAreaEntities[];
extern StageAreaUpdate g_calincaRuinsAAreaScripts[];
extern signed char g_calincaRuinsAAreaCountingGroups[10][4];

extern ActorFunc *g_calincaRuinsBActorTypes[];
extern ModelFunc *g_calincaRuinsBModelTypes[];
extern SceneObjectFunc g_calincaRuinsBObjectTypes[];
extern UnitFunc g_calincaRuinsBUnitTypes[];
extern Handler g_calincaRuinsBSmallTypes[];
extern SpawnTrigger *g_calincaRuinsBSpawnTriggers[];
extern GroupSpawn *g_calincaRuinsBSpawnGroups[];
extern AreaSignal g_calincaRuinsBAreaSignals[];
extern StagePaletteFade g_calincaRuinsBPaletteFades[];
extern EventSceneStepFunc g_calincaRuinsBEventScenes[];
extern MainDiscSegment g_calincaRuinsBVoiceClipsHigh[];
extern AreaDoor *g_calincaRuinsBAreaDoors[];
extern AreaCamera g_calincaRuinsBAreaCameras[];
extern MapRenderSettings g_calincaRuinsBAreaDrawSettings[];
extern MapTileTextures g_calincaRuinsBMapTileTextures;
extern uint32_t g_calincaRuinsBAreaFogLevels[];
extern BackgroundLayerSettings **g_calincaRuinsBBackgroundLayers[];
extern uint32_t *g_calincaRuinsBBackdrops[];
extern EntitySpawn *g_calincaRuinsBAreaEntities[];
extern StageAreaUpdate g_calincaRuinsBAreaScripts[];
extern signed char g_calincaRuinsBAreaCountingGroups[12][2];

extern ActorFunc *g_calincaRuinsCActorTypes[];
extern ModelFunc *g_calincaRuinsCModelTypes[];
extern SceneObjectFunc g_calincaRuinsCObjectTypes[];
extern UnitFunc g_calincaRuinsCUnitTypes[];
extern SmallEntityFunc g_calincaRuinsCSmallTypes[];
extern SpawnTrigger *g_calincaRuinsCSpawnTriggers[];
extern GroupSpawn *g_calincaRuinsCSpawnGroups[];
extern AreaSignal g_calincaRuinsCAreaSignals[];
extern StagePaletteFade g_calincaRuinsCPaletteFades[];
extern EventSceneStepFunc g_calincaRuinsCEventScenes[];
extern MainDiscSegment g_calincaRuinsCVoiceClipsHigh[];
extern AreaDoor *g_calincaRuinsCAreaDoors[];
extern AreaCamera g_calincaRuinsCAreaCameras[];
extern MapRenderSettings g_calincaRuinsCAreaDrawSettings[];
extern MapTileTextures g_calincaRuinsCMapTileTextures;
extern uint32_t g_calincaRuinsCAreaFogLevels[];
extern BackgroundLayerSettings **g_calincaRuinsCBackgroundLayers[];
extern uint32_t *g_calincaRuinsCBackdrops[];
extern EntitySpawn *g_calincaRuinsCAreaEntities[];
extern Handler g_calincaRuinsCAreaScripts[];
extern signed char g_calincaRuinsCCountingGroups[][2];

extern StageEncounters g_calincaRuinsCEncounters;
extern uint8_t g_calincaRuinsCCellZones[];
extern MainDiscSegment g_calincaRuinsCVoiceClips[];
extern signed char g_calincaRuinsCSpawnerKinds[];
void PrepareCalincaRuinsC_Area(void);

void DrawMapCalincaRuins(void);
void DrawMinimapCalincaRuins(void);
void PrepareCalincaRuinsA_Area(void);
void PrepareCalincaRuinsB_Area(void);

#endif
