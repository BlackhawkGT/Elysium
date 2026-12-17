#include "background_layer_data.h"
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
#include "glydes_base_stage.h"
#include "glydes_base_events.h"
#include "entity_allocators.h"
#include "gameplay_state.h"
#include "world_functions.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "sound_names.h"
#include "calbania_island_map.h"
#include "main_resource_updates.h"

/* 0x800E7830 */
void UpdateGlydesBaseA_Area0(StageEventState *state)
{
    SmallEntity *messageTrigger;
    int music;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = -1;
            music = 0x28;
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1) == 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_1_DROPPED) != 0) {
                    state->step = 5;
                    SpawnGlydesBaseGateKey(0);
                } else {
                    state->step = 1;
                    music = 0x25;
                    SpawnCountingGroup(4);
                }
            }
            PlaySoundAlways(music);
            if (state->step != 1) {
                return;
            }
        case 1:
            if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_1_DROPPED) == 0 &&
                ShowGlydesBaseMissionIntro(&g_stageEventState, MESSAGE_GLYDES_BASE_A_SHIPS_MISSION) != 0) {
                state->step++;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_1_DROPPED) != 0) {
                state->step++;
                state->subPhase = 60;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                return;
            }
            break;
        case 3:
            if (--state->subPhase == 0) {
                state->step++;
                StartEventScene(EVENT_SCENE_CALBANIA_22);
                return;
            }
            break;
        case 4:
            state->step++;
            SpawnGlydesBaseGateKey(0);
            PlaySoundAlways(0x28);
            messageTrigger = CreateSmallEntity();
            if (messageTrigger != 0) {
                messageTrigger->flags = 1;
                messageTrigger->type = 0x1b;
                messageTrigger->variant = 0;
                messageTrigger->extra.gameFlag = -1;
                messageTrigger->spawn.values.spawnValue = 3;
                messageTrigger->spawn.settings.spawnSetting3 = 9;
                return;
            }
            break;
        case 5:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1) != 0) {
                state->step++;
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
    }
}

/* 0x800E7A50 */
void UpdateGlydesBaseA_Area1(StageEventState *state)
{
    int music;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            if (g_eventSceneFlags != 0) {
                return;
            }
            state->step = -1;
            music = 0x28;
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_2) == 0) {
                state->step = 1;
                SetGameFlag(FLAG_DOOR_LOCKED(2));
                music = 0x2a;
                if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_2_DROPPED) != 0) {
                    state->step = 9;
                    SpawnGlydesBaseGateKey(1);
                } else {
                    SpawnCountingGroup(5);
                    music = 0x26;
                }
            }
            PlaySoundAlways(music);
            if (state->step != 1) {
                return;
            }
        case 1:
            if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_2_DROPPED) == 0 &&
                ShowGlydesBaseMissionIntro(&g_stageEventState, MESSAGE_GLYDES_BASE_A_CONTROL_TOWER_MISSION) != 0) {
                state->step++;
                return;
            }
            break;
        case 2:
            state->step++;
            g_glydesBaseEnemiesLeft = 6;
            SpawnCountingGroup(0);
            SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_A_ABOVE_YOU);
            return;
        case 3:
            if (g_glydesBaseEnemiesLeft <= 0) {
                state->step++;
                g_glydesBaseEnemiesLeft = 6;
                SpawnCountingGroup(0);
                return;
            }
            break;
        case 4:
            if (g_glydesBaseEnemiesLeft <= 0) {
                state->step++;
                g_glydesBaseEnemiesLeft = 6;
                SpawnCountingGroup(0);
                return;
            }
            break;
        case 5:
            if (g_glydesBaseEnemiesLeft <= 0) {
                state->step++;
                g_glydesBaseEnemiesLeft = 1;
                SpawnCountingGroup(1);
                return;
            }
            break;
        case 6:
            if (g_glydesBaseEnemiesLeft <= 0) {
                state->subPhase = 60;
                state->step++;
                g_glydesBaseCountdown = 0;
                SetGameFlag(FLAG_GLYDES_BASE_A_ENEMIES_DEFEATED);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                return;
            }
            break;
        case 7:
            if (--state->subPhase == 0) {
                state->step++;
                StartEventScene(EVENT_SCENE_CALBANIA_22);
                return;
            }
            break;
        case 8:
            state->step++;
            SpawnGlydesBaseGateKey(1);
            PlaySoundAlways(0x28);
            return;
        case 9:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_2) != 0) {
                state->step++;
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
            }
    }
}

/* 0x800E75BC */
void PrepareGlydesBaseA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_currentArea == 0) {
        SetGameFlag(FLAG_GLYDES_BASE_A_AREA0_VISITED);
    }
    if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_2_DROPPED) != 0) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
    }
}

/* 0x800E7374 */
void SetupGlydesBaseA(void)
{
    g_actorTypes = g_glydesBaseAActorTypes;
    g_modelTypes = g_glydesBaseAModelTypes;
    g_objectTypes = g_glydesBaseAObjectTypes;
    g_unitTypes = g_glydesBaseAUnitTypes;
    g_smallTypes = g_glydesBaseASmallTypes;
    g_stageSpawnTriggers = g_glydesBaseASpawnTriggers;
    g_stageSpawnGroups = g_glydesBaseASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_glydesBaseAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = g_glydesBaseACellZones;
    ResetSpawners(0x14);
    g_stageEventScenes = g_glydesBaseAEventScenes;
    g_stageVoiceClips = g_glydesBaseAVoiceClips;
    g_stageVoiceClipsHigh = g_glydesBaseAVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapCalbaniaIsland;
}

/* 0x800E8408 */
void UpdateGlydesBaseA_Area3(StageEventState *state)
{
    if ((state->step == 0) && (g_eventSceneFlags == 0)) {
        state->step = 1;
        StartEventScene(EVENT_SCENE_CALBANIA_21);
    }
}

/* 0x800E8454 */
uint32_t ShowGlydesBaseMissionIntro(StageEventState *state, int message)
{
    switch (state->subPhase) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, message);
            state->subPhase++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subPhase++;
            break;
        case 2:
            ControlEntityPools(POOLS_EFFECTS, POOLS_REMOVE);
            if (g_dialogueEvent.active == 0) {
                state->subPhase++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800E85E0 */
Model *SpawnGlydesBaseGateKey(int itemIndex)
{
    Model *item;
    int row;

    row = itemIndex << 2;
    item = CreateStageModel();
    if (item != 0) {
        item->flags = 1;
        item->type = 0x42;
        item->subtype = 0;
        item->variant = 1;
        item->spawnFlags |= 2;
        item->position.components.x.parts.units = ((uint16_t *)g_glydesBaseItemSpots)[row];
        row++;
        item->position.components.y.parts.units = ((uint16_t *)g_glydesBaseItemSpots)[row];
        row++;
        item->position.components.z.parts.units = ((uint16_t *)g_glydesBaseItemSpots)[row];
        item->spawn.settings.spawnSetting = itemIndex;
    }
    return item;
}

extern StageAreaUpdate g_glydesBaseAAreaUpdates[];

/* 0x800E77EC */
void UpdateGlydesBaseA(void)
{
    StageAreaUpdate *areaScripts = g_glydesBaseAAreaUpdates;
    areaScripts[g_currentArea](&g_stageEventState);
}

extern MapTileTextures g_glydesBaseAMapTileTextures;
extern uint32_t g_glydesBaseAFogLevels[];
extern MapRenderSettings g_glydesBaseAAreaDrawSettings[];
extern BackgroundLayerSettings **g_glydesBaseABackgroundLayers[];
extern uint32_t *g_glydesBaseABackdrops[];
extern EntitySpawn *g_glydesBaseAAreaEntities[];
extern AreaCamera g_glydesBaseAAreaCameras[];
extern AreaDoor *g_glydesBaseAAreaDoors[];

/* 0x800E748C */
void EnterGlydesBaseA_Area(int mode)
{
    LoadMapRenderHeader(&g_glydesBaseAMapTileTextures, g_glydesBaseAFogLevels,
                        &g_glydesBaseAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_glydesBaseABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_glydesBaseABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_glydesBaseAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_glydesBaseAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareGlydesBaseA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_glydesBaseAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
