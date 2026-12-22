#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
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
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* clang-format off */
/* 0x800ED5B8 */
EntitySpawn g_sulphurBottomBArea3Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 11, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_B_GRAMPS_LOOKING_FOR_YOU }, 128, -1, -128, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ED5CC */
EntitySpawn g_sulphurBottomBArea4Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 1, 2, 0, MESSAGE_SULPHUR_BOTTOM_B_SERVBOT_FOUND_BOOKS }, 40, -1, -40, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ED5E0 */
EntitySpawn g_sulphurBottomBArea5Story2To4Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 2, 0, MESSAGE_SULPHUR_BOTTOM_B_SERVBOT_NICE_SHIP }, 64, -1, 448, 0 }, /* Townsperson (Sulphur-Bottom) */
};
/* clang-format on */

/* clang-format off */
/* 0x800ED5F4 */
EntitySpawn g_sulphurBottomBArea5Story5To10Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 2, 0, MESSAGE_SULPHUR_BOTTOM_B_SERVBOT_WATERBEDS }, 64, -1, 448, 0 }, /* Townsperson (Sulphur-Bottom) */
};
/* clang-format on */

/* 0x800E7190 */
void EnterSulphurBottomB_Area(int mode)
{
    LoadMapRenderHeader(&g_sulphurBottomBMapTileTextures, g_sulphurBottomBFogLevels,
                        &g_sulphurBottomBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_sulphurBottomBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_sulphurBottomBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_sulphurBottomBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_sulphurBottomBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSulphurBottomB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    if (g_gameplayState.storyProgress == 2 && !IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN))
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToArea6;
    else if (g_gameplayState.storyProgress == 4 && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_KEY))
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToArea6;
    else if (g_gameplayState.storyProgress == 10 && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_SECOND_KEY))
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToArea6;
    else if (g_gameplayState.storyProgress == 13 && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_THIRD_KEY))
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToArea6;
    else if (g_gameplayState.storyProgress == 16 && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FOURTH_KEY))
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToDeck;
    else
        g_sulphurBottomBArea0Doors[0] = g_sulphurBottomBArea0DoorToArea1;
    g_areaDoors = g_sulphurBottomBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area < 3u ? DrawMinimapSulphurBottom : 0;
}

/* 0x800E75B0 */
void UpdateSulphurBottomB(void)
{
    g_sulphurBottomBAreaUpdates[g_currentArea](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E768C */
void UpdateStageAreaActors(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_stageAreaActors, 3);
        state->step++;
    }
}

void UpdateSaulKadaDesertArea1_Story13To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaDesertStageAreaActors, 3);
        state->step++;
    }
}

/* 0x800E74F8 */
void PrepareSulphurBottomB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA4);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA5);
    switch (g_currentArea) {
        case 4:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA4);
            break;
        case 5:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA5);
            break;
    }
    ClearGameFlag(0x686);
    if (g_currentArea == 2) {
        FadeAudioChannelsToLevel(AUDIO_CHANNELS_ALL_STREAMS, 273, 0, 0);
    } else {
        RestoreAudioChannelLevels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
    }
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E760C */
void UpdateSulphurBottomB_CrewDeck(StageEventState *state)
{
    if (!state->step) {
        if (g_storyProgress == 2 && IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN) &&
            !IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_REPEATED)) {
            StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_64);
            return;
        }
        ++state->step;
    }
}

/* 0x800E78DC */
void UpdateSulphurBottomB_Area6(StageEventState *state)
{
    switch (g_storyProgress) {
        case 2:
            if (!IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_64);
                return;
            }
            break;
        case 4:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_KEY)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_65);
                return;
            }
            break;
        case 10:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_SECOND_KEY)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_66);
                return;
            }
            break;
        case 13:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_THIRD_KEY)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_67);
            }
    }
}

/* 0x800E76D8 */
void UpdateSulphurBottomB_StorageRoom(StageEventState *state)
{
    if (!state->step) {
        if (g_gameplayState.storyProgress < 17) {
            if (g_gameplayState.storyProgress >= 5)
                SpawnStageEntity(g_sulphurBottomBStorageRoomModel1);
            if (g_gameplayState.storyProgress >= 11)
                SpawnStageEntity(g_sulphurBottomBStorageRoomModel2);
            if (g_gameplayState.storyProgress >= 14)
                SpawnStageEntity(g_sulphurBottomBStorageRoomModel3);
        }
        ++state->step;
    }
}

/* 0x800E778C */
void UpdateSulphurBottomB_Area3(StageEventState *state)
{
    if (!state->step) {
        if (g_storyProgress == 2 && !IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN))
            SpawnStageEntities(g_sulphurBottomBArea3Actor, 1);
        ++state->step;
    }
}

/* 0x800E77F8 */
void UpdateSulphurBottomB_Area4(StageEventState *state)
{
    if (!state->step) {
        if (g_storyProgress >= 11 && g_storyProgress < 14)
            SpawnStageEntities(g_sulphurBottomBArea4Actor, 1);
        ++state->step;
    }
}

/* 0x800E785C */
void UpdateSulphurBottomB_Area5(StageEventState *state)
{
    if (state->step == 0) {
        if (g_storyProgress >= 2 && g_storyProgress < 5) {
            SpawnStageEntities(g_sulphurBottomBArea5Story2To4Actor, 1);
            state->step++;
        } else {
            if (g_storyProgress >= 5 && g_storyProgress < 11) {
                SpawnStageEntities(g_sulphurBottomBArea5Story5To10Actor, 1);
            }
            state->step++;
        }
    }
}
