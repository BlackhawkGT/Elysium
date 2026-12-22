#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_ruins_stage.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"

/* 0x800E78F0 */
void UpdateCalincaRuinsA_Area7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BARRIER_KEY)) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_25_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_25_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_COVERED_OPENING);
        }
    }
}

/* 0x800E75C0 */
void UpdateCalincaRuinsA_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BARRIER_KEY) && g_playerOnEntity != 0) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_21_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_21_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_WEAK_FLOOR);
        }
    }
}

/* 0x800E769C */
void UpdateCalincaRuinsA_Area5(StageEventState *state)
{
    switch (state->step) {
        case 0:
            state->step++;
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_BLUE_BARRIER_RELEASED) != 0) {
                state->step = 2;
            }
            break;
        case 1:
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_BLUE_BARRIER_RELEASED) != 0 && g_dialogueEvent.active == 0) {
                state->step++;
                StartEventScene(EVENT_SCENE_CALINCA_RUINS_48);
            }
            break;
        case 2:
            state->step++;
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED) != 0) {
                state->step = 4;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED) != 0 && g_dialogueEvent.active == 0) {
                state->step++;
                StartEventScene(EVENT_SCENE_CALINCA_RUINS_48);
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E741C */
void UpdateCalincaRuinsA_Area0(StageEventState *state)
{
    SmallEntity *hint;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            SetGameFlag(FLAG_CALINCA_RUINS_A_AREA0_VISITED);
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_1F_SHOWN)) {
                SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_1F_SHOWN);
                hint = SpawnCalincaMessageTrigger(0xe, MESSAGE_CALINCA_RUINS_A_ONE_KEY_LEFT);
                if (hint != 0) {
                    hint->position.x = 30; /* ShowMessageAfterDelay waits this many frames */
                }
            }
        case 1:
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_20_SHOWN)) {
                state->step++;
                SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_20_SHOWN);
                return;
            }
            break;
        case 2:
            if (g_playerPosZ.parts.units < -3072) {
                state->subStep = -16;
                state->step++;
                return;
            }
            break;
        case 3:
            if (g_playerPosY.parts.units <= -512) {
                state->subStep--;
                if (state->subStep == 0) {
                    state->step++;
                    return;
                }
            } else {
                state->step = -1;
                return;
            }
            break;
        case 4:
            if (g_playerPosZ.parts.units < -3072) {
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_SHOOT_WEAK_FLOOR);
                state->step++;
            }
    }
}

/* 0x800E7120 */
void SetupCalincaRuinsA(void)
{
    g_actorTypes = g_calincaRuinsAActorTypes;
    g_modelTypes = g_calincaRuinsAModelTypes;
    g_objectTypes = g_calincaRuinsAObjectTypes;
    g_unitTypes = g_calincaRuinsAUnitTypes;
    g_smallTypes = g_calincaRuinsASmallTypes;
    g_stageSpawnTriggers = g_calincaRuinsASpawnTriggers;
    g_stageSpawnGroups = g_calincaRuinsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_calincaRuinsAAreaSignals;
    g_stagePaletteFades = g_calincaRuinsAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x14);
    g_stageEventScenes = g_calincaRuinsAEventScenes;
    g_stageEventScene08 = 0;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_calincaRuinsAVoiceClipsHigh;
    SetupStageAudio(MUSIC_CALINCA_RUINS, 1);
    g_stageMapDrawer = DrawMapCalincaRuins;
    g_minimapDrawer = DrawMinimapCalincaRuins;
}

/* 0x800E73D8 */
void UpdateCalincaRuinsA(void)
{
    StageAreaUpdate *areaScripts = g_calincaRuinsAAreaScripts;
    areaScripts[g_currentArea](&g_stageEventState);
}

/* 0x800E7788 */
void UpdateCalincaRuinsA_Area6(StageEventState *state)
{
    uint16_t x;
    uint16_t y;
    uint16_t z;

    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BARRIER_KEY) != 0)
        return;

    x = g_player.position.components.x.parts.units;
    y = g_player.position.components.y.parts.units;
    z = g_player.position.components.z.parts.units;
    if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_22_SHOWN) && (uint16_t)(x + 2559) < 3071 && (int16_t)z < 2048 &&
        (int16_t)z > 1024) {
        SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_22_SHOWN);
        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_DEAD_END);
    }
    if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_23_SHOWN) && (int16_t)y < -1024 && (int16_t)x < -1536 &&
        (int16_t)x > -2560 && (int16_t)z < 1024) {
        SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_23_SHOWN);
        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_WATCH_WEAK_FLOOR);
    }
    if (!IsGameFlagSet(FLAG_CALINCA_RUINS_A_HINT_24_SHOWN) && ((uint32_t)y << 16) == 0 && (int16_t)x < -1536 &&
        (int16_t)x > -2560 && (int16_t)z < 1024) {
        SetGameFlag(FLAG_CALINCA_RUINS_A_HINT_24_SHOWN);
        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_A_WAY_UP);
    }
}

/* 0x800E7368 */
void PrepareCalincaRuinsA_Area(void)
{
    unsigned hasKey = 0;
    int slot;
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BARRIER_KEY))
        hasKey = 1;
    slot = g_calincaRuinsAAreaCountingGroups[g_currentArea][hasKey];
    if (slot >= 0)
        SpawnCountingGroup(slot);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* 0x800E7238 */
void EnterCalincaRuinsA_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaRuinsAMapTileTextures, g_calincaRuinsAAreaFogLevels,
                        &g_calincaRuinsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaRuinsABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaRuinsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaRuinsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaRuinsAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaRuinsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calincaRuinsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7590 */
void CalincaRuinsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E763C */
void CalincaRuinsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E766C */
void CalincaRuinsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E795C */
void CalincaRuinsA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
