#include "angles.h"
#include "area_transition.h"
#include "calbania_island_map.h"
#include "calbania_plains_stage.h"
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
#include "map_streams.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"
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
