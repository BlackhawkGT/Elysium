#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "elysium_stage.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "gameplay_state.h"
#include "world_functions.h"
#include "sound_names.h"
#include "elysium_map.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "main_tables.h"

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
    SetStageAudioParameters(0x49, 1, 2, 2);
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

extern StageAreaUpdate g_elysiumAreaScripts[];

/* 0x800E7C70 */
void UpdateElysium(void)
{
    g_elysiumAreaScripts[g_currentArea](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}
