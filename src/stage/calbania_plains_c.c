#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"
#include "calbania_plains_stage.h"
#include "map_streams.h"
#include "stage_loading.h"
#include "calbania_island_map.h"
#include "sound_names.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7460 */
void PrepareCalbaniaPlainsC_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.storyProgress < 17) {
        SetAreaAutoNav(5, g_calbaniaPlainsCEarlyAutoNavTargets, g_calbaniaPlainsCEarlyAutoNavExits);
    } else {
        SetAreaAutoNav(5, g_calbaniaPlainsCLateAutoNavTargets, g_calbaniaPlainsCLateAutoNavExits);
    }
    if (g_gameplayState.location.bytes.area == 0) {
        if (g_gameplayState.storyProgress == 8) {
            if (IsGameFlagSet(FLAG_CALBANIA_PLAINS_C_SCENE_57_SEEN) == 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (73 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute,
                                 1);
            }
        } else if (g_gameplayState.storyProgress < 17) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (73 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 0);
        } else {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (73 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        }
    }
}

/* 0x800E76A0 */
void UpdateStageAreaSpawnPair(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_stageAreaSpawnPair, 2);
        state->step++;
    }
}

void UpdateSulphurBottomA_Area1_Story14To16(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

void UpdateSulphurBottomDock_FlyingShipDock(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomDockStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E756C */
void UpdateSulphurBottomA_Area1_Story5To10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7480 */
void UpdateSulphurBottomA_Area1_Story2To4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7658 */
void UpdateSulphurBottomA_Area1_Story11To13(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7664 */
void UpdateYosyonkeCityArea0_Story17To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        state->step++;
    }
}

/* 0x800E755C */
void UpdateYosyonkeCityArea0_Story2To14(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        state->step++;
    }
}

/* 0x800E76EC */
void UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7734 */
void KitoVillage_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77B0 */
void KitoVillage_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7810 */
void KitoVillage_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7534 */
void NinoRuinsB_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E75E0 */
void NinoRuinsB_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7728 */
void NinoRuinsB_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7744 */
void NinoRuinsB_UpdateAreaDefault4(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7760 */
void NinoRuinsB_UpdateAreaDefault5(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E777C */
void NinoRuinsB_UpdateAreaDefault6(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7868 */
void NinoRuinsB_UpdateAreaDefault7(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7884 */
void NinoRuinsB_UpdateAreaDefault8(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E78A0 */
void NinoRuinsB_UpdateAreaDefault9(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E75DC */
void NinoRuinsC_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7F48 */
void NinoRuinsC_UpdateAreaDefault10(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7F64 */
void NinoRuinsC_UpdateAreaDefault11(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E8084 */
void NinoRuinsC_UpdateAreaDefault12(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E80A0 */
void NinoRuinsC_UpdateAreaDefault13(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E80BC */
void NinoRuinsC_UpdateAreaDefault14(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E817C */
void NinoRuinsC_UpdateAreaDefault15(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77A8 */
void NinoRuinsC_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7A54 */
void NinoRuinsC_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7B74 */
void NinoRuinsC_UpdateAreaDefault4(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7B90 */
void NinoRuinsC_UpdateAreaDefault5(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7BAC */
void NinoRuinsC_UpdateAreaDefault6(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7CC4 */
void NinoRuinsC_UpdateAreaDefault7(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7CE0 */
void NinoRuinsC_UpdateAreaDefault8(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7E28 */
void NinoRuinsC_UpdateAreaDefault9(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E74DC */
void NinoRuinsD_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E75E4 */
void NinoRuinsD_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77EC */
void NinoRuinsD_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E8768 */
void UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E8784 */
void UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E71C4 */
void SetupCalbaniaPlainsC(void)
{
    unsigned i;
    g_actorTypes = g_calbaniaPlainsCActorTypes;
    g_modelTypes = g_calbaniaPlainsCModelTypes;
    g_objectTypes = g_calbaniaPlainsCObjectTypes;
    g_unitTypes = g_calbaniaPlainsCUnitTypes;
    g_smallTypes = g_calbaniaPlainsCSmallTypes;
    g_stageSpawnTriggers = g_calbaniaPlainsCSpawnTriggers;
    g_stageSpawnGroups = g_calbaniaPlainsCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_calbaniaPlainsCEventScenes;
    g_stageVoiceClips = g_calbaniaPlainsCVoiceClips;
    g_stageVoiceClipsHigh = g_calbaniaPlainsCVoiceClipsHigh;
    SetupStageAudio(MUSIC_CALBANIA_PLAINS_B, 0);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapCalbaniaIsland;
    g_stageMapDrawer = DrawMapCalbaniaIsland;
}

/* 0x800E7330 */
void EnterCalbaniaPlainsC_Area(int mode)
{
    LoadMapRenderHeader(&g_calbaniaPlainsCMapTileTextures, g_calbaniaPlainsCAreaFogLevels,
                        &g_calbaniaPlainsCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calbaniaPlainsCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calbaniaPlainsCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calbaniaPlainsCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calbaniaPlainsCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalbaniaPlainsC_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calbaniaPlainsCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
