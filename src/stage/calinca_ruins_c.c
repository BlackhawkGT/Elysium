#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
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
#include "world_units.h"
#include "calinca_ruins_stage.h"
#include "gameplay_state.h"
#include "scene_event_runners.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "handler_tables.h"
#include "sound_names.h"
#include "main_resource_slots.h"
#include "main_resource_updates.h"

/* 0x800E771C */
void UpdateCalincaRuinsC_Area0(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_10_SHOWN)) {
        SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_10_SHOWN);
        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_THREE_REAVERBOTS_AHEAD);
    }
}

/* 0x800E7994 */
SmallEntity *SpawnCalincaMessageTrigger(uint8_t variant, uint16_t message)
{
    SmallEntity *hint = CreateSmallEntity();
    if (hint) {
        hint->flags = ENTITY_ACTIVE;
        hint->type = 0x1b;
        hint->variant = variant;
        hint->extra.gameFlag = -1;
        hint->spawn.values.spawnValue = message;
        hint->spawn.settings.spawnSetting3 = 0x10;
    }
    return hint;
}

/* 0x800E7B28 */
void UpdateCalincaRuinsC_Area5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (state->step == 0) {
        state->step++;
        RestoreAudioChannelLevels(4, 546, 0);
        if (g_storyProgress <= 16) {
            if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FOURTH_KEY)) {
                SpawnStageEntities(g_calincaRuinsCArea5Entities, 1);
            }
        }
    }
}

/* 0x800E7F04 */
void UpdateCalincaRuinsC_Area8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(0x683)) {
                if (!IsGameFlagSet(FLAG_CALINCA_RUINS_KEY_FOUND)) {
                    state->step++;
                    SpawnStageEntities(g_calincaRuinsCArea8Entities, 1);
                }
            }
            break;
        case 1:
            if (IsGameFlagSet(0x683) && g_dialogueEvent.active == 0) {
                state->step++;
                BeginDialogueWithEntity(&g_playerEntity, 0x33, 1, MESSAGE_CALINCA_RUINS_C_ALL_KEYS_FOUND);
                SetGameFlag(FLAG_DOOR_LOCKED(5));
                SetGameFlag(ITEM_FLAG_BASE + ITEM_FOURTH_KEY);
                SetGameFlag(FLAG_CALINCA_RUINS_KEY_FOUND);
                return;
            }
            break;
    }
}

/* 0x800E7D88 */
void UpdateCalincaRuinsC_Area7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(0x683)) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_KEY_FOUND)) {
            if (state->step == 0) {
                state->step = 1;
                RestoreAudioChannelLevels(4, 546, 0);
                SpawnStageEntities(g_calincaRuinsCArea7Entities, 1);
                if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_19_SHOWN)) {
                    SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_19_SHOWN);
                    SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_WEAK_GUARDIAN);
                }
            }
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_1B_SHOWN) && g_playerPosZ.parts.units < -2304) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_1B_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_LAST_KEY_AHEAD);
            }
        }
    } else {
        switch (state->step) {
            case 0:
                if (IsGameFlagSet(FLAG_CALINCA_RUINS_RIMBLEMENJI_DEFEATED)) {
                    state->step = 2;
                    return;
                }
                state->step++;
                SetGameFlag(FLAG_DOOR_LOCKED(6));
                SetGameFlag(FLAG_DOOR_LOCKED(7));
                StartEventScene(EVENT_SCENE_CALINCA_RUINS_4A);
                break;
            case 1:
                if (IsGameFlagSet(FLAG_CALINCA_RUINS_RIMBLEMENJI_DEFEATED)) {
                    state->step++;
                    ClearGameFlag(FLAG_DOOR_LOCKED(6));
                    ClearGameFlag(FLAG_DOOR_LOCKED(7));
                    StartEventScene(EVENT_SCENE_CALINCA_RUINS_4B);
                }
                break;
        }
    }
}

/* 0x800E73E0 */
void SetupCalincaRuinsC(void)
{
    g_actorTypes = g_calincaRuinsCActorTypes;
    g_modelTypes = g_calincaRuinsCModelTypes;
    g_objectTypes = g_calincaRuinsCObjectTypes;
    g_unitTypes = g_calincaRuinsCUnitTypes;
    g_smallTypes = g_calincaRuinsCSmallTypes;
    g_stageSpawnTriggers = g_calincaRuinsCSpawnTriggers;
    g_stageSpawnGroups = g_calincaRuinsCSpawnGroups;
    g_stageEncounters = &g_calincaRuinsCEncounters;
    g_areaSignals = g_calincaRuinsCAreaSignals;
    g_stagePaletteFades = g_calincaRuinsCPaletteFades;
    g_cellZones = g_calincaRuinsCCellZones;
    ResetSpawners(0x16);
    g_stageEventScenes = g_calincaRuinsCEventScenes;
    g_stageEventScene08 = 0;
    g_stageVoiceClips = g_calincaRuinsCVoiceClips;
    g_stageVoiceClipsHigh = g_calincaRuinsCVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 3);
    SetStageAudioParameters(0x34, 0x103, 2, 1);
    g_stageMapDrawer = DrawMapCalincaRuins;
    g_minimapDrawer = DrawMinimapCalincaRuins;
}

/* 0x800E7654 */
void PrepareCalincaRuinsC_Area(void)
{
    signed char *spawnerKinds = g_calincaRuinsCSpawnerKinds;
    int group;
    SetSpawnerKindsEnabled(2, spawnerKinds[g_gameplayState.location.bytes.area]);
    group = g_calincaRuinsCCountingGroups[g_gameplayState.location.bytes.area][0];
    if (group >= 0)
        SpawnCountingGroup(group);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

extern Handler g_calincaRuinsCAreaScripts[];

/* 0x800E76D8 */
void UpdateCalincaRuinsC(void)
{
    Handler *areaScripts = g_calincaRuinsCAreaScripts;
    areaScripts[g_currentArea](&g_stageEventState);
}

/* 0x800E7524 */
void EnterCalincaRuinsC_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaRuinsCMapTileTextures, g_calincaRuinsCAreaFogLevels,
                        &g_calincaRuinsCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaRuinsCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaRuinsCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaRuinsCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaRuinsCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaRuinsC_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calincaRuinsCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
