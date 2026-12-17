#include "flag_names.h"
#include "game_functions.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "game_globals.h"
#include "ruminoa_stages.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "sound_names.h"
#include "shop_scene_steps.h"

/* 0x800E7464 */
void UpdateRuminoaA(void)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_SHOP_REQUESTED))
        SetupEventScene(EVENT_SCENE_SHOP);
}

/* 0x800E71B0 */
void SetupRuminoaA(void)
{
    g_actorTypes = g_ruminoaAActorTypes;
    g_modelTypes = g_ruminoaAModelTypes;
    g_objectTypes = g_ruminoaAObjectTypes;
    g_unitTypes = g_ruminoaAUnitTypes;
    g_smallTypes = g_ruminoaASmallTypes;
    g_stageSpawnTriggers = g_ruminoaASpawnTriggers;
    g_stageSpawnGroups = g_ruminoaASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_ruminoaAEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    if ((g_gameplayState.storyProgress == 6 && IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) ||
        (g_gameplayState.storyProgress == 9 && IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)))
        SetupStageAudio(MUSIC_NINO_ISLAND_BATTLE, 0);
    else
        SetupStageAudio(MUSIC_NINO_ISLAND, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800E7300 */
void EnterRuminoaA_Area(int mode)
{
    LoadMapRenderHeader(&g_ruminoaAMapTileTextures, g_ruminoaAFogLevels,
                        &g_ruminoaAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ruminoaABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ruminoaABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ruminoaAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ruminoaAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_ruminoaAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
