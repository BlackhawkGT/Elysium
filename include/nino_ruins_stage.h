#ifndef MML2_NINO_RUINS_STAGE_H
#define MML2_NINO_RUINS_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"

void DrawMapNinoRuins(void);
void DrawMapNinoRuins_NinoRuinsB(void);
extern ActorFunc *g_ninoRuinsAActorTypes[];
extern ModelFunc *g_ninoRuinsAModelTypes[];
extern SceneObjectFunc g_ninoRuinsAObjectTypes[];
extern UnitFunc g_ninoRuinsAUnitTypes[];
extern SmallEntityFunc g_ninoRuinsASmallTypes[];
extern SpawnTrigger *g_ninoRuinsASpawnTriggers[];
extern GroupSpawn *g_ninoRuinsASpawnGroups[];
extern StagePaletteFade g_ninoRuinsAPaletteFades[];
extern EventSceneStepFunc g_ninoRuinsAEventScenes[];
extern MainDiscSegment g_ninoRuinsAVoiceClips[];
extern MainDiscSegment g_ninoRuinsAVoiceClipsHigh[];
extern AreaDoor *g_ninoRuinsAAreaDoors[];
extern AreaCamera g_ninoRuinsAAreaCameras[];
extern MapRenderSettings g_ninoRuinsAAreaDrawSettings[];
extern MapTileTextures g_ninoRuinsAMapTileTextures;
extern uint32_t g_ninoRuinsAFogLevels[];
extern BackgroundLayerSettings **g_ninoRuinsABackgroundLayers[];
extern uint32_t *g_ninoRuinsABackdrops[];
extern EntitySpawn *g_ninoRuinsAAreaEntities[6];
extern StageAreaUpdate *g_ninoRuinsAAreaUpdates[];
void PrepareNinoRuinsA_Area(void);

extern ActorFunc *g_ninoRuinsBActorTypes[];
extern ModelFunc *g_ninoRuinsBModelTypes[];
extern SceneObjectFunc g_ninoRuinsBObjectTypes[];
extern UnitFunc g_ninoRuinsBUnitTypes[];
extern SmallEntityFunc g_ninoRuinsBSmallTypes[];
extern SpawnTrigger *g_ninoRuinsBSpawnTriggers[];
extern GroupSpawn *g_ninoRuinsBSpawnGroups[];
extern StagePaletteFade g_ninoRuinsBPaletteFades[];
extern EventSceneStepFunc g_ninoRuinsBEventScenes[];
extern MainDiscSegment g_ninoRuinsBVoiceClips[];
extern MainDiscSegment g_ninoRuinsBVoiceClipsHigh[];
extern AreaDoor *g_ninoRuinsBAreaDoors[];
extern AreaCamera g_ninoRuinsBAreaCameras[];
extern MapRenderSettings g_ninoRuinsBAreaDrawSettings[];
extern MapTileTextures g_ninoRuinsBMapTileTextures;
extern uint32_t g_ninoRuinsBFogLevels[];
extern BackgroundLayerSettings **g_ninoRuinsBBackgroundLayers[];
extern uint32_t *g_ninoRuinsBBackdrops[];
extern EntitySpawn *g_ninoRuinsBAreaEntities[];
extern StageAreaUpdate *g_ninoRuinsBAreaUpdates[];
void PrepareNinoRuinsB_Area(void);

extern ActorFunc *g_ninoRuinsCActorTypes[];
extern ModelFunc *g_ninoRuinsCModelTypes[];
extern SceneObjectFunc g_ninoRuinsCObjectTypes[];
extern UnitFunc g_ninoRuinsCUnitTypes[];
extern SmallEntityFunc g_ninoRuinsCSmallTypes[];
extern SpawnTrigger *g_ninoRuinsCSpawnTriggers[];
extern GroupSpawn *g_ninoRuinsCSpawnGroups[];
extern StagePaletteFade g_ninoRuinsCPaletteFades[];
extern EventSceneStepFunc g_ninoRuinsCEventScenes[];
extern MainDiscSegment g_ninoRuinsCVoiceClips[];
extern MainDiscSegment g_ninoRuinsCVoiceClipsHigh[];
extern AreaDoor *g_ninoRuinsCAreaDoors[];
extern AreaCamera g_ninoRuinsCAreaCameras[];
extern MapRenderSettings g_ninoRuinsCAreaDrawSettings[];
extern MapTileTextures g_ninoRuinsCMapTileTextures;
extern uint32_t g_ninoRuinsCFogLevels[];
extern BackgroundLayerSettings **g_ninoRuinsCBackgroundLayers[];
extern uint32_t *g_ninoRuinsCBackdrops[];
extern EntitySpawn *g_ninoRuinsCAreaEntities[];
extern StageAreaUpdate *g_ninoRuinsCAreaUpdates[];
void PrepareNinoRuinsC_Area(void);

extern AreaSignal g_ninoRuinsAAreaSignals[];
extern EntitySpawn g_ninoRuinsBUnderwaterEntities[2];
extern EntitySpawn g_ninoRuinsCUnderwaterEntities[2];

extern ActorFunc *g_ninoRuinsDActorTypes[];
extern ModelFunc *g_ninoRuinsDModelTypes[];
extern SceneObjectFunc g_ninoRuinsDObjectTypes[];
extern UnitFunc g_ninoRuinsDUnitTypes[];
extern SmallEntityFunc g_ninoRuinsDSmallTypes[];
extern SpawnTrigger *g_ninoRuinsDSpawnTriggers[];
extern GroupSpawn *g_ninoRuinsDSpawnGroups[];
extern StagePaletteFade g_ninoRuinsDPaletteFades[];
extern EventSceneStepFunc g_ninoRuinsDEventScenes[];
extern MainDiscSegment g_ninoRuinsDVoiceClips[];
extern MainDiscSegment g_ninoRuinsDVoiceClipsHigh[];
extern AreaDoor *g_ninoRuinsDAreaDoors[];
extern AreaCamera g_ninoRuinsDAreaCameras[];
extern MapRenderSettings g_ninoRuinsDAreaDrawSettings[];
extern MapTileTextures g_ninoRuinsDMapTileTextures;
extern uint32_t g_ninoRuinsDFogLevels[];
extern BackgroundLayerSettings **g_ninoRuinsDBackgroundLayers[];
extern uint32_t *g_ninoRuinsDBackdrops[];
extern EntitySpawn *g_ninoRuinsDAreaEntities[];
extern StageAreaUpdate *g_ninoRuinsDAreaUpdates[];
void PrepareNinoRuinsD_Area(void);

extern EntitySpawn g_ninoRuinsDUnderwaterEntities[2];

void UpdateNinoRuinsB_Area2(StageEventState *state);
void UpdateNinoRuinsC_Area14_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area8_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area4_Story11To20(StageEventState *state);
void UpdateNinoRuinsArea1(StageEventState *state);
void UpdateNinoRuinsB_Area5(StageEventState *state);
void UpdateNinoRuinsD_Area3(StageEventState *state);
void UpdateNinoRuinsD_Area6(StageEventState *state);

void UpdateNinoRuinsA_Area1(StageEventState *state);
extern EntitySpawn g_ninoRuinsDArea7Fish[4];
void UpdateNinoRuinsD_Area7(StageEventState *state);

#endif
