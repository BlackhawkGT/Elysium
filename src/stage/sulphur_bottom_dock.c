#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "stage_loading.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "shop_scene_steps.h"
#include "sound_names.h"

/* 0x800E728C */
void SetupSulphurBottomDock(void)
{
    g_actorTypes = g_sulphurBottomDockActorTypes;
    g_modelTypes = g_sulphurBottomDockModelTypes;
    g_objectTypes = g_sulphurBottomDockObjectTypes;
    g_unitTypes = g_sulphurBottomDockUnitTypes;
    g_smallTypes = g_sulphurBottomDockSmallTypes;
    g_stageSpawnTriggers = g_sulphurBottomDockSpawnTriggers;
    g_stageSpawnGroups = g_sulphurBottomDockSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_sulphurBottomDockWalkRoutes;
    g_stageEventScenes = g_sulphurBottomDockEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_SULPHUR_BOTTOM_DOCK, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapSulphurBottom;
}

/* 0x800E7530 */
void UpdateSulphurBottomDock(void)
{
    g_sulphurBottomDockAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventState);
    if (g_eventSceneFlags == 0 && IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (g_gameplayState.location.bytes.area == 1 && IsGameFlagSet(FLAG_SHOP_REQUESTED))
        SetupEventScene(EVENT_SCENE_SHOP);
}

/* 0x800E7630 */
void UpdateIcefieldA_Area1_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_stageAreaFirstSpawn, 1);
        SpawnStageEntities(g_stageAreaSecondSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaFirstAndSecondSpawn(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_sulphurBottomDockStageAreaSecondSpawn, 1);
        state->step++;
    }
}

/* 0x800E7744 */
void UpdateStageAreaFirstAndSecondSpawns(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_yosyonkeDStageAreaSecondSpawns, 3);
        state->step++;
    }
}

void UpdateStageAreaFirstAndSecondSpawns_SulphurBottomDock(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_stageAreaSecondSpawns, 3);
        state->step++;
    }
}

/* 0x800E7584 */
void UpdateYosyonkeD_Area0_Story2To14(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_yosyonkeDStageAreaSecondSpawns, 3);
        state->step++;
    }
}

/* 0x800E7678 */
void UpdateYosyonkeD_Area0_Story15To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_yosyonkeDStageAreaSecondSpawns, 3);
        state->step++;
    }
}

/* 0x800E739C */
void EnterSulphurBottomDockArea(int mode)
{
    LoadMapRenderHeader(&g_sulphurBottomDockMapTileTextures, g_sulphurBottomDockFogLevels,
                        &g_sulphurBottomDockAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_sulphurBottomDockBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_sulphurBottomDockBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_sulphurBottomDockAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_sulphurBottomDockAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSulphurBottomDockArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_sulphurBottomDockAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area == 0 ? DrawMinimapSulphurBottom : 0;
}

/* 0x800E768C */
void UpdateSulphurBottomDock_JunkShop_Story5To10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_sulphurBottomDockJunkShopStory5To10Actor, 1);
        state->step++;
    }
}

/* 0x800E76E8 */
void UpdateSulphurBottomDock_JunkShop_Story11To13(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_sulphurBottomDockJunkShopStory11To13Actor, 1);
        state->step++;
    }
}

/* 0x800E77A0 */
void UpdateSulphurBottomDock_JunkShop_Story17To18(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_sulphurBottomDockJunkShopStory17To18Actors, 3);
        state->step++;
    }
}
