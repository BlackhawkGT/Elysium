#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "elysium_map.h"
#include "elysium_stage.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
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
#include "main_tables.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

extern StageAreaUpdate g_elysiumAreaScripts[];

/* clang-format off */
/* 0x800F9808 */
EntitySpawn g_elysiumCenterMessageTriggers[2] = {
    { ENTITY_ACTIVE, 22, SPAWN_SMALL, 0x00, 0x1B, 0,  0, 0, { MESSAGE_ELYSIUM_MASTERS_BUILDING, 0, 18, 0 },   -1, -1, -1, 0x152 },
    { ENTITY_ACTIVE, 23, SPAWN_SMALL, 0x00, 0x1B, 0, 13, 0, { MESSAGE_ELYSIUM_ELEVATOR_NEEDS_REFRACTOR, 0, 18, 1 }, 1678, -1, -1, 0x158 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9880 */
EntitySpawn g_elysiumCenterReaverbots[11] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  4, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -769,  7936, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  5, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -769,  2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  6, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1280, -769,  8960, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  7, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1280, -769,  8960, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  8, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304, -769,  5888, 2304 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  9, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  2304, -769,  5888, 1792 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304, -769, -2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  2304, -769, -2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 },     0, -769, -5120, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 }, -5120, -769,     0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 },  5120, -769,     0,    0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9830 */
EntitySpawn g_elysiumCenterUnit1Es[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 0, 1, 0, 0 },     0, -768, -3856, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 1, 1, 0, 0 }, -3856, -768,     0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 2, 1, 0, 0 },     0, -768,  3856,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 3, 0, 0, 0 },  3856, -768,     0, 1024 },
};
/* clang-format on */

/* 0x800E7E88 */
void UpdateElysiumArea2(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(&g_elysiumUnit1Es[1], 3);
        state->entities[1].header->spawn.settings.spawnSetting2 = 1;
        state->entities[2].header->spawn.settings.spawnSetting2 = 0;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        SpawnStageEntities(g_elysiumArea2MessageTrigger, 1);
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E7F14 */
void UpdateElysiumArea3(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 0;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 0;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        SpawnStageEntities(g_elysiumArea3Horokko, 1);
        RestoreAudioChannelLevels(4, 546, 0);
        state->step++;
    }
}

/* 0x800E7FA4 */
void UpdateElysiumArea4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 0;
        state->entities[1].header->spawn.settings.spawnSetting2 = 1;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E7324 */
void SetupElysium(void)
{
    g_actorTypes = g_elysiumActorTypes;
    g_modelTypes = g_elysiumModelTypes;
    g_objectTypes = g_elysiumObjectTypes;
    g_unitTypes = g_elysiumUnitTypes;
    g_smallTypes = g_elysiumSmallTypes;
    g_stageSpawnTriggers = g_elysiumSpawnTriggers;
    g_stageSpawnGroups = g_elysiumSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_elysiumAreaSignals;
    g_stagePaletteFades = g_elysiumPaletteFades;
    g_cellZones = g_elysiumCellZones;
    ResetSpawners(0);
    g_stageEventScenes = g_elysiumEventScenes;
    g_stageVoiceClips = g_elysiumVoiceClips;
    g_stageVoiceClipsHigh = g_elysiumVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    SetStageAudioParameters(MUSIC_ELYSIUM, 1, 2, 2);
    g_minimapDrawer = DrawMinimapElysium;
    g_stageMapDrawer = DrawMapElysium;
}

/* 0x800E7458 */
void EnterElysiumArea(int mode)
{
    LoadMapRenderHeader(&g_elysiumMapTileTextures,
                        g_gameplayState.location.bytes.area != 1 ? (void *)g_elysiumFogLevels
                                                                 : (void *)g_elysiumArea1FogLevels,
                        &g_elysiumAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_elysiumBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_elysiumBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_elysiumAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_elysiumAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareElysiumArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_elysiumAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.location.bytes.area == 1) {
        SetAudioModeFlags(1);
        SelectSpecialWeaponMode(0);
    } else {
        SetAudioModeFlags(0);
        SelectSpecialWeaponMode(1);
    }
}

/* 0x800E8028 */
void UpdateElysiumArea5(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 0;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        SpawnStageEntities(g_elysiumArea5Horokkos, 2);
        RestoreAudioChannelLevels(4, 546, 0);
        state->step++;
    }
}

/* 0x800E80B8 */
void UpdateElysiumArea6(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 0;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E813C */
void UpdateElysiumArea7(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 0;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        SpawnStageEntities(g_elysiumArea7Horokkos, 3);
        RestoreAudioChannelLevels(4, 546, 0);
        state->step++;
    }
}

/* 0x800E81CC */
void UpdateElysiumArea8(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E8460 */
void UpdateElysiumArea13(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E8250 */
void UpdateElysiumArea9(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 0;
        state->entities[1].header->spawn.settings.spawnSetting2 = 0;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E82D4 */
void UpdateElysiumArea10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 1;
        state->entities[2].header->spawn.settings.spawnSetting2 = 0;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E8358 */
void UpdateElysiumArea11(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 1;
        state->entities[1].header->spawn.settings.spawnSetting2 = 1;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 0;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E83DC */
void UpdateElysiumArea12(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_elysiumUnit1Es, 4);
        state->entities[0].header->spawn.settings.spawnSetting2 = 0;
        state->entities[1].header->spawn.settings.spawnSetting2 = 1;
        state->entities[2].header->spawn.settings.spawnSetting2 = 1;
        state->entities[3].header->spawn.settings.spawnSetting2 = 1;
        FadeAudioChannelsToLevel(4, 273, 0, 0);
        state->step++;
    }
}

/* 0x800E7C70 */
void UpdateElysium(void)
{
    g_elysiumAreaScripts[g_currentArea](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E75D0 */
void PrepareElysiumArea(void)
{
    int flagSet;
    uint32_t i;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
        i++;
    } while (i < 8);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_GROUP_STAGE);
        i++;
    } while (i < 11);
    switch (g_currentArea) {
        case 0:
            flagSet = IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED);
            if (flagSet == 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            break;
        case 1:
            flagSet = IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED);
            if (flagSet == 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 1);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            } else {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 0);
            }
            break;
        case 2:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            break;
        case 3:
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA3);
            break;
        case 4:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA4);
            break;
        case 5:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA5);
            break;
        case 6:
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA6);
            break;
        case 7:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA7);
            break;
        case 8:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA8);
            break;
        case 9:
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA9);
            break;
        case 10:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA10);
            break;
        case 11:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA11);
            break;
        case 12:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA12);
            break;
        case 13:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA13);
        default:
            break;
    }
}

/* 0x800E7DB4 */
void UpdateElysium_ShuttleBay(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            FadeAudioChannelsToLevel(4, 273, 0, 0);
            state->step++;
        case 1:
            flagSet = IsGameFlagSet(FLAG_ELYSIUM_SHUTTLE_BAY_SCENE_SEEN);
            if (flagSet == 0) {
                SetGameFlag(FLAG_ELYSIUM_SHUTTLE_BAY_SCENE_SEEN);
                StartEventScene(EVENT_SCENE_ELYSIUM);
                return;
            }
            if (IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED) != 0 &&
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR) == 0) {
                SpawnStageEntities(g_elysiumShuttleBayEntities, 3);
            } else {
                SpawnStageEntities(g_elysiumShuttleBayEntities, 2);
            }
            state->step++;
        case 2:
            break;
    }
}

/* 0x800E7CCC */
void UpdateElysium_CenterArea(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_elysiumCenterUnit1Es, 4);
            SpawnStageEntities(g_elysiumCenterMessageTriggers, 2);
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR) != 0 ||
                IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED) == 0) {
                FadeAudioChannelsToLevel(4, 273, 0, 0);
            }
            state->step++;
        case 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR) == 0 &&
                IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED) != 0) {
                SpawnStageEntities(g_elysiumCenterReaverbots, 11);
                RestoreAudioChannelLevels(4, 546, 0);
                state->step++;
            }
        case 2:
            break;
    }
}
