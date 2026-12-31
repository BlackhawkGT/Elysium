#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_52.h"
#include "stage_loading.h"

/* 0x800E7038 */
void SetupStage52(void)
{
    g_actorTypes = g_stage52ActorTypes;
    g_modelTypes = g_stage52ModelTypes;
    g_objectTypes = g_stage52ObjectTypes;
    g_unitTypes = g_stage52UnitTypes;
    g_smallTypes = g_stage52SmallTypes;
    g_stageSpawnTriggers = g_stage52SpawnTriggers;
    g_stageSpawnGroups = g_stage52SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stage52PaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage52EmptyEventScenes;
    g_stageVoiceClips = g_stageVoiceClipList;
    g_stageVoiceClipsHigh = g_emptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

/* 0x800E7294 */
void UpdateStage52(void)
{
    if (g_currentArea == 0 && g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE52);
        g_stageEventStep++;
    }
}

extern MapTileTextures g_stage52MapTileTextures;
extern uint8_t g_stage52AreaFogLevels[][128];
extern MapRenderSettings g_stage52AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage52BackgroundLayers[];
extern uint32_t *g_stage52Backdrops[];
extern EntitySpawn *g_stage52AreaEntities[];
extern AreaCamera g_stage52AreaCameras[];

/* 0x800E712C */
void EnterStage52Area(int mode)
{
    LoadMapRenderHeader(&g_stage52MapTileTextures, g_stage52AreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_stage52AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage52BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage52Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage52AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage52AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage52AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
