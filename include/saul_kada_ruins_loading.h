#ifndef MML2_SAUL_KADA_RUINS_LOADING_H
#define MML2_SAUL_KADA_RUINS_LOADING_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_globals.h"
#include "main_disc.h"
#include "map_render_state.h"
#include "saul_kada_scene_colors.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"

extern ActorFunc *g_saulKadaRuinsAActorTypes[];
extern AreaCamera g_saulKadaRuinsAAreaCameras[];
extern AreaDoor *g_saulKadaRuinsAAreaDoors[];
extern MapRenderSettings g_saulKadaRuinsAAreaDrawSettings[];
extern EntitySpawn *g_saulKadaRuinsAAreaEntities[];
extern uint32_t *g_saulKadaRuinsABackdrops[];
extern BackgroundLayerSettings **g_saulKadaRuinsABackgroundLayers[];
extern EventSceneStepFunc g_saulKadaRuinsAEventScenes[];
extern uint32_t g_saulKadaRuinsAFogLevels[];
extern MapTileTextures g_saulKadaRuinsAMapTileTextures;
extern ModelFunc *g_saulKadaRuinsAModelTypes[];
extern SceneObjectFunc g_saulKadaRuinsAObjectTypes[];
extern SceneObjectFunc g_saulKadaRuinsBObjectTypes[];
extern StagePaletteFade g_saulKadaRuinsAPaletteFades[];
extern SmallEntityFunc g_saulKadaRuinsASmallTypes[];
extern GroupSpawn *g_saulKadaRuinsASpawnGroups[];
extern SpawnTrigger *g_saulKadaRuinsASpawnTriggers[];
extern UnitFunc g_saulKadaRuinsAUnitTypes[];
/* Several Saul Kada Ruins stages define their own table under each of these names. */
extern AreaSignal g_saulKadaRuinsAreaSignals[];
extern AreaSignal g_saulKadaRuinsBSaulKadaRuinsAreaSignals[];
extern MainDiscSegment g_saulKadaRuinsVoiceClips[];
extern MainDiscSegment g_saulKadaRuinsVoiceClipsHigh[];
extern uint32_t g_saulKadaRuinsArea0FogLevels[];
extern uint32_t g_saulKadaRuinsESaulKadaRuinsArea0FogLevels[];
extern AreaCamera g_saulKadaRuinsBAreaCameras[];
extern AreaDoor *g_saulKadaRuinsBAreaDoors[];
extern MapRenderSettings g_saulKadaRuinsBAreaDrawSettings[];
extern EntitySpawn *g_saulKadaRuinsBAreaEntities[];
extern uint32_t *g_saulKadaRuinsBBackdrops[];
extern BackgroundLayerSettings **g_saulKadaRuinsBBackgroundLayers[];
extern uint32_t g_saulKadaRuinsBFogLevels[];
extern MapTileTextures g_saulKadaRuinsBMapTileTextures;
extern ActorFunc *g_saulKadaRuinsCActorTypes[];
extern uint32_t g_saulKadaRuinsCArea0FogLevels[];
extern AreaCamera g_saulKadaRuinsCAreaCameras[];
extern AreaDoor *g_saulKadaRuinsCAreaDoors[];
extern MapRenderSettings g_saulKadaRuinsCAreaDrawSettings[];
extern EntitySpawn *g_saulKadaRuinsCAreaEntities[];
extern AreaSignal g_saulKadaRuinsCAreaSignals[];
extern uint32_t *g_saulKadaRuinsCBackdrops[];
extern BackgroundLayerSettings **g_saulKadaRuinsCBackgroundLayers[];
extern uint8_t g_saulKadaRuinsCCellZones[];
extern StageEncounters g_saulKadaRuinsCEncounters;
extern EventSceneStepFunc g_saulKadaRuinsCEventScenes[];
extern uint32_t g_saulKadaRuinsCFogLevels[];
extern MapTileTextures g_saulKadaRuinsCMapTileTextures;
extern ModelFunc *g_saulKadaRuinsCModelTypes[];
extern SceneObjectFunc g_saulKadaRuinsCObjectTypes[];
extern StagePaletteFade g_saulKadaRuinsCPaletteFades[];
extern SmallEntityFunc g_saulKadaRuinsCSmallTypes[];
extern GroupSpawn *g_saulKadaRuinsCSpawnGroups[];
extern SpawnTrigger *g_saulKadaRuinsCSpawnTriggers[];
extern UnitFunc g_saulKadaRuinsCUnitTypes[];
extern MainDiscSegment g_saulKadaRuinsCVoiceClips[];
extern MainDiscSegment g_saulKadaRuinsCVoiceClipsHigh[];
void DrawMapSaulKadaRuins(void);

#endif
