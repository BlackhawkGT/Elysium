#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_57.h"
#include "scene_data.h"
#include "yosyonke_city.h"
#include "sound_names.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7018 */
void SetupStage57(void)
{
    g_actorTypes = g_stage57ActorTypes;
    g_modelTypes = g_stage57ModelTypes;
    g_objectTypes = g_stage57ObjectTypes;
    g_unitTypes = g_stage57UnitTypes;
    g_smallTypes = g_stage57SmallTypes;
    g_stageSpawnTriggers = g_stage57SpawnTriggers;
    g_stageSpawnGroups = g_stage57SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage57EventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
}

/* 0x800E7254 */
void UpdateStage57(void)
{
    if (g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE57);
        g_stageEventStep++;
    }
}

extern MapTileTextures g_stage57MapTileTextures;
extern uint32_t g_stage57FogLevels[];
extern MapRenderSettings g_stage57AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage57BackgroundLayers[];
extern uint32_t *g_stage57Backdrops[];
extern EntitySpawn *g_stage57AreaEntities[];
extern AreaCamera g_stage57AreaCameras[];
extern AreaDoor *g_stage57AreaDoors[];

/* 0x800E70F4 */
void EnterStage57Area(int mode)
{
    LoadMapRenderHeader(&g_stage57MapTileTextures, g_stage57FogLevels,
                        &g_stage57AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage57BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage57Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage57AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage57AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage57AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
