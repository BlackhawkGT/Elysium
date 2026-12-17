#ifndef MML2_MANDA_RUINS_STAGE_H
#define MML2_MANDA_RUINS_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "map_render_settings.h"
#include "state_tables.h"
#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "stage_data.h"
#include "entity_spawn.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"

void PrepareMandaRuinsA_Area(void);
void PrepareMandaRuinsB_Area(void);
void DrawMapMandaRuins(void);
void DrawMinimapMandaRuins(void);
void MandaRuinsASpawner_RunVariant(SmallEntity *self);

extern SmallEntityFunc g_mandaRuinsASpawnerVariants[];

extern SmallEntityFunc g_mandaRuinsASpawnerStates[];
extern SmallEntityFunc g_mandaRuinsBSpawnerStates[];
extern SmallEntityFunc g_mandaRuinsCSpawnerStates[];
extern SmallEntityFunc g_mandaRuinsBSpawnerVariants[];
extern SmallEntityFunc g_mandaRuinsCSpawnerVariants[];
extern SmallEntityFunc g_mandaRuinsASpawnerVariant0Steps[];
extern SmallEntityFunc g_mandaRuinsASpawnerVariant3Steps[];
extern SmallEntityFunc g_mandaRuinsBSpawnerVariant2Steps[];
extern SpawnSpot g_mandaRuinsAInmiiSpots0[4];
extern SpawnSpot g_mandaRuinsAInmiiSpots1[4];
extern SpawnSpot g_mandaRuinsAInmiiSpots2[4];
extern int16_t g_mandaRuinsASpawnDistances[16];
extern SpawnSpot g_jakkoKind2SpawnSpots[4];
extern SpawnSpot g_mandaRuinsCJakko1Spots[3];
extern SpawnSpot g_mandaRuinsCJakko2Spots[3];
void SpawnInmiiAt(SpawnSpot *placement);
void SpawnCountedJakkoKind2(SpawnSpot *position, uint32_t stageFlag);
void SpawnCountedJakkoKind6(SpawnSpot *position, uint32_t stageFlag);

typedef struct AreaZone {
    int32_t type;
    signed char x, z;
    uint8_t width;
    uint8_t depth;
} AreaZone;

extern AreaZone g_mandaRuinsBTriggerArea0[3];

typedef struct MandaInmiiSpawnerData {
    uint8_t _00;
    uint8_t row;
    uint8_t timers[3];
    uint8_t spots[3];
} MandaInmiiSpawnerData;

extern ActorFunc *g_mandaRuinsAActorTypes[];
extern SceneObjectFunc g_mandaRuinsAObjectTypes[35];
extern UnitFunc g_mandaRuinsAUnitTypes[17];
extern SmallEntityFunc g_mandaRuinsASmallTypes[28];
/* The code that reads these is linked into several files, and each of them defines its own tables under these
   names. */
extern BackgroundLayerSettings **g_stageBackgroundLayers[];
extern BackgroundLayerSettings **g_motherZoneFStageBackgroundLayers[];
extern BackgroundLayerSettings **g_defensePlatformBStageBackgroundLayers[];
extern BackgroundLayerSettings **g_defensePlatformAStageBackgroundLayers[];
extern BackgroundLayerSettings **g_calbaniaPlainsBStageBackgroundLayers[];
extern BackgroundLayerSettings **g_calbaniaPlainsAStageBackgroundLayers[];
extern uint32_t *g_stageBackdrops[];
extern uint32_t *g_motherZoneFStageBackdrops[];
extern EntitySpawn *g_stageAreaEntities[];
extern EntitySpawn *g_motherZoneFStageAreaEntities[];
extern AreaDoor *g_stageAreaDoors[];
extern AreaDoor *g_motherZoneFStageAreaDoors[];
extern AreaCamera g_stageAreaCameras[];
extern AreaCamera g_motherZoneFStageAreaCameras[];
extern MapRenderSettings g_stageAreaDrawSettings[];
extern MapRenderSettings g_motherZoneFStageAreaDrawSettings[];
extern MapTileTextures g_stageMapTileTextures;
extern MapTileTextures g_motherZoneFStageMapTileTextures;
extern uint32_t g_stageFogLevels[];
extern ModelFunc *g_mandaRuinsAModelTypes[];
extern SpawnTrigger *g_mandaRuinsASpawnTriggers[];
extern GroupSpawn *g_mandaRuinsASpawnGroups[];
extern AreaSignal g_mandaRuinsAAreaSignals[];
extern StagePaletteFade g_mandaRuinsAPaletteFades[];
extern EventSceneStepFunc g_mandaRuinsAEventScenes[];
extern MainDiscSegment g_mandaRuinsAVoiceClips[];
extern MainDiscSegment g_mandaRuinsAVoiceClipsHigh[];

extern ActorFunc *g_mandaRuinsBActorTypes[];
extern SceneObjectFunc g_mandaRuinsBObjectTypes[35];
extern UnitFunc g_mandaRuinsBUnitTypes[17];
extern SmallEntityFunc g_mandaRuinsBSmallTypes[28];
extern StageAreaUpdate *g_mandaRuinsBAreaUpdates[];
extern AreaDoor *g_mandaRuinsBAreaDoors[];
extern BackgroundLayerSettings **g_mandaRuinsBBackgroundLayers[];
extern uint32_t *g_mandaRuinsBBackdrops[];
extern EntitySpawn *g_mandaRuinsBAreaEntities[];
extern ModelFunc *g_mandaRuinsBModelTypes[];
extern SpawnTrigger *g_mandaRuinsBSpawnTriggers[];
extern GroupSpawn *g_mandaRuinsBSpawnGroups[];
extern AreaSignal g_mandaRuinsBAreaSignals[];
extern StagePaletteFade g_mandaRuinsBPaletteFades[];
extern EventSceneStepFunc g_mandaRuinsBEventScenes[];
extern MainDiscSegment g_mandaRuinsBVoiceClips[];
extern MainDiscSegment g_mandaRuinsBVoiceClipsHigh[];
extern AreaCamera g_mandaRuinsBAreaCameras[];
extern MapRenderSettings g_mandaRuinsBAreaDrawSettings[];
extern MapTileTextures g_mandaRuinsBMapTileTextures;
extern uint32_t g_mandaRuinsBFogLevels[];

extern ActorFunc *g_mandaRuinsCActorTypes[];
extern SceneObjectFunc g_mandaRuinsCObjectTypes[35];
extern UnitFunc g_mandaRuinsCUnitTypes[17];
extern SmallEntityFunc g_mandaRuinsCSmallTypes[28];
extern AreaDoor *g_mandaRuinsCAreaDoors[];
extern BackgroundLayerSettings **g_mandaRuinsCBackgroundLayers[];
extern uint32_t *g_mandaRuinsCBackdrops[];
extern EntitySpawn *g_mandaRuinsCAreaEntities[];
extern ModelFunc *g_mandaRuinsCModelTypes[];
extern SpawnTrigger *g_mandaRuinsCSpawnTriggers[];
extern GroupSpawn *g_mandaRuinsCSpawnGroups[];
extern AreaSignal g_mandaRuinsCAreaSignals[];
extern StagePaletteFade g_mandaRuinsCPaletteFades[];
extern EventSceneStepFunc g_mandaRuinsCEventScenes[];
extern MainDiscSegment g_mandaRuinsCVoiceClips[];
extern MainDiscSegment g_mandaRuinsCVoiceClipsHigh[];
extern AreaCamera g_mandaRuinsCAreaCameras[];
extern MapRenderSettings g_mandaRuinsCAreaDrawSettings[];
extern MapTileTextures g_mandaRuinsCMapTileTextures;
extern uint32_t g_mandaRuinsCFogLevels[];

#endif
