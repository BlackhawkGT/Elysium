#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_ruins_stage.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "handler_tables.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_e_stage_flags.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "main_resource_slots.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "quailbon.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern Handler g_calincaRuinsCAreaScripts[];

/* 0x80102E48 */
/* Three x, y, z and heading groups, one for each Mammoo. */
int16_t g_pitMammooSpots[12] = {
    -768, -512, 640, 1024, 256, -512, 640, 1024, -1792, -512, 640, 1024,
};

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
    SetStageAudioParameters(MUSIC_CALINCA_RUINS, 0x103, 2, 1);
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

/* 0x800E7A28 */
void CopyKimotomaEStageFlags(void)
{
    uint16_t *flagPair;
    uint32_t remaining;
    flagPair = g_kimotomaEDefeatFlags;
    remaining = 17;
    do {
        if (IsStageFlagSet(flagPair[0]) != 0) {
            SetGameFlag(flagPair[1]);
        }
        flagPair += 2;
    } while (remaining-- > 0);
}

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

/* 0x800E7778 */
void UpdateCalincaRuinsC_Area1(CalincaAreaEventState *event)
{
    int j;
    int mammoosInPits;
    SmallEntity *spawnedEntity;
    Actor *mammoo;
    switch (event->state) {
        case 0:
            for (mammoosInPits = 0; mammoosInPits < 3; mammoosInPits++) {
                j = mammoosInPits << 2;
                mammoo = CreateActor();
                if (mammoo != 0) {
                    event->ents[mammoosInPits] = mammoo;
                    mammoo->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    mammoo->spawnFlags |= 2;
                    mammoo->type = 0x34;
                    mammoo->subtype = 5;
                    if (IsGameFlagSet(g_pitMammooFlags[mammoosInPits]) == 0) {
                        mammoo->variant = 0;
                        mammoo->statsRow = 5;
                        mammoo->spawn.settings.spawnSetting3 = 0;
                        mammoo->position.components.x.parts.units = g_pitMammooSpots[j++];
                        mammoo->position.components.y.parts.units = g_pitMammooSpots[j++];
                        mammoo->position.components.z.parts.units = g_pitMammooSpots[j++];
                        mammoo->rotation.heading = g_pitMammooSpots[j];
                    } else {
                        mammoo->variant = 1;
                        mammoo->spawn.settings.spawnSetting3 = mammoosInPits;
                    }
                }
            }
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            event->state = 1;
            event->timer = 600;
        case 1:
            mammoosInPits = 0;
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_1) != 0) {
                mammoosInPits = 1;
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_2) != 0) {
                mammoosInPits++;
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_3) != 0) {
                mammoosInPits++;
                ClearGameFlag(FLAG_DOOR_LOCKED(3));
            }
            if (mammoosInPits == 1 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_13_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_13_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_FIRST_DOOR_OPEN);
            } else if (mammoosInPits == 2 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_14_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_14_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_SECOND_DOOR_OPEN);
            } else if (mammoosInPits == 3 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_15_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_15_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_LAST_DOOR_OPEN);
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_11_SHOWN) == 0 && mammoosInPits == 0) {
                j = event->timer;
                if (j != 0) {
                    j--;
                    if (j == 0) {
                        SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_11_SHOWN);
                        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_DOORS_STAY_LOCKED);
                    }
                    event->timer = j;
                }
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_12_SHOWN) == 0) {
                for (j = 0; j < 3; j++) {
                    mammoo = event->ents[j];
                    if (!(mammoo->flags & ENTITY_ACTIVE)) {
                        SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_12_SHOWN);
                        spawnedEntity = SpawnCalincaMessageTrigger(0xe, MESSAGE_CALINCA_RUINS_C_REAVERBOTS_REGENERATE);
                        if (spawnedEntity != 0) {
                            spawnedEntity->position.x = 30; /* frames for ShowMessageAfterDelay to wait */
                        }
                    }
                }
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7BC0 */
void UpdateCalincaRuinsC_Area6(StageEventState *state)
{
    SmallEntity *spawned;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            FadeAudioChannelsToLevel(4, 273, 0, 0);
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            state->step = 2;
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_AREA6_SCENE_SEEN)) {
                state->step = 1;
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                                   POOLS_REMOVE);
                SetGameFlag(FLAG_CALINCA_RUINS_C_AREA6_SCENE_SEEN);
                StartEventScene(EVENT_SCENE_CALINCA_RUINS_49);
                return;
            }
            break;
        case 1:
            if (g_eventSceneFlags == 0) {
                state->step++;
                return;
            }
            break;
        case 2:
            state->step++;
            SpawnStageEntities(g_calincaRuinsCArea6Entities, 4);
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_16_SHOWN)) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_16_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_UNDERGROUND_PLACE);
                return;
            }
            break;
        case 3:
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_22_SHOWN) &&
                IsGameFlagSet(FLAG_CALINCA_RUINS_C_KEYHOLES_EXAMINED)) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_22_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_THREE_KEYHOLES);
                spawned = SpawnCalincaMessageTrigger(0xe, MESSAGE_CALINCA_RUINS_C_CARRY_KEY_REAVERBOT);
                if (spawned != 0) {
                    spawned->position.x = 600; /* frames for ShowMessageAfterDelay to wait */
                }
            }
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_1) &&
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_2) &&
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LAST_ROOM_KEY_3)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(4));
            }
    }
}

/* 0x800E7A98 */
void CalincaRuinsC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AC8 */
void CalincaRuinsC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AF8 */
void CalincaRuinsC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
