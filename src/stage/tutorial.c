#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "spawn_group_queries.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "drache_ships.h"
#include "entity_descriptor_creation.h"
#include "player_input_views.h"
#include "save_state_views.h"
#include "stage_55.h"
#include "stage_loading.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "main_controller_poll.h"
#include "message_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "common_map.h"
#include "main_resource_bits.h"
#include "main_resource_updates.h"
#include "main_task_switch.h"
#include "sound_names.h"

/* 0x800E7570 */
void UpdateTutorialArea2(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            ClearGameFlag(FLAG_DOOR_LOCKED(1));
            ClearGameFlag(FLAG_DOOR_LOCKED(2));
            state->step++;
            /* fall through */
        case 1:
            if (!IsGameFlagSet(0x687)) {
                if (!IsStageFlagSet(STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_1_DEFEATED) &&
                    !IsStageFlagSet(STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_2_DEFEATED))
                    return;
                SpawnStageEntity(g_tutorialArea2SmallEntity);
                state->step++;
            }
    }
}

/* 0x800E767C */
void UpdateTutorialArea4(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        SetGameFlag(FLAG_DOOR_LOCKED(2));
        SetGameFlag(FLAG_TUTORIAL_AREA4_CHEST_UNOPENED);
        state->step++;
    }
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ACCESSORY_PACK_ALPHA)) {
        ClearGameFlag(FLAG_TUTORIAL_AREA4_CHEST_UNOPENED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
    }
}

/* 0x800E775C */
void UpdateTutorialArea6(StageEventState *state)
{
    switch (state->step) {
        case 2:
            break;
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            ClearGameFlag(FLAG_TUTORIAL_AREA6_FIGHT_ACTIVE);
            if (!IsGameFlagSet(FLAG_TUTORIAL_AREA6_FIGHT_WON)) {
                if (g_dialogueEvent.active == 0 && IsGameFlagSet(0x68d)) {
                    SetGameFlag(FLAG_TUTORIAL_AREA6_FIGHT_ACTIVE);
                    state->step = 1;
                }
            } else {
                state->step = 2;
            }
            break;
        case 1:
            if (!GetTriggerGroupAlive()) {
                SetGameFlag(FLAG_TUTORIAL_AREA6_FIGHT_WON);
                ClearGameFlag(FLAG_TUTORIAL_AREA6_FIGHT_ACTIVE);
                state->step++;
            }
            break;
    }
    if (!IsGameFlagSet(FLAG_TUTORIAL_AREA6_FIGHT_ACTIVE))
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
}

/* 0x800E7074 */
void SetupTutorial(void)
{
    g_actorTypes = g_tutorialActorTypes;
    g_modelTypes = g_tutorialModelTypes;
    g_objectTypes = g_tutorialObjectTypes;
    g_unitTypes = g_tutorialUnitTypes;
    g_smallTypes = g_tutorialSmallTypes;
    g_stageSpawnTriggers = g_tutorialSpawnTriggers;
    g_stageSpawnGroups = g_tutorialSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_tutorialAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x11);
    g_stageEventScenes = g_tutorialEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_TUTORIAL, 1);
    g_stageMapDrawer = DrawMapCommon;
    g_minimapDrawer = DrawMinimapGuildAndTutorialRuins;
}

/* 0x800E7174 */
void EnterTutorialArea(int mode)
{
    LoadMapRenderHeader(&g_tutorialMapTileTextures, g_tutorialFogLevels,
                        &g_tutorialAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_tutorialBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_tutorialBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_tutorialAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_tutorialAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_tutorialAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.location.bytes.area != 0) {
        SelectSpecialWeaponMode(1);
        return;
    }
    SelectSpecialWeaponMode(0);
}

/* 0x800E72E8 */
void UpdateTutorial(void)
{
    StageEventState *state = &g_stageEventState;
    StageAreaUpdate *areaEvents = g_tutorialAreaUpdates;
    areaEvents[g_currentArea](state);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7518 */
void Tutorial_UnlockDoors0To2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
}

/* 0x800E7624 */
void Tutorial_UnlockDoors0To2_2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
}

/* 0x800E7704 */
void Tutorial_UnlockDoors0To2_3(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
}

/* 0x800E7344 */
void UpdateTutorialArea0(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            ClearGameFlag(FLAG_TUTORIAL_END_REQUESTED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            if (IsGameFlagSet(FLAG_TUTORIAL_AREA6_FIGHT_WON)) {
                SpawnStageEntity(g_tutorialArea0ActorAfterFight);
                ClearGameFlag(FLAG_TUTORIAL_AREA0_DOOR_1_UNLOCKED);
                state->step = 1;
                break;
            }
            SpawnStageEntity(g_tutorialArea0Actor);
            state->step = 2;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_TUTORIAL_AREA6_FIGHT_WON))
                break;
            SetGameFlag(FLAG_TUTORIAL_AREA0_DOOR_1_UNLOCKED);
            ClearGameFlag(FLAG_TUTORIAL_AREA0_DOOR_1_UNLOCKED);
            ClearGameFlag(0x685);
            ClearGameFlag(0x686);
            ClearGameFlag(0x687);
            ClearGameFlag(0x688);
            ClearGameFlag(0x68c);
            ClearGameFlag(0x68d);
            ClearGameFlag(0x68f);
            ClearGameFlag(0x690);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_1_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_2_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_1_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_2_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_3_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_4_DEFEATED);
            ClearStageFlag(STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_5_DEFEATED);
            state->step = 2;
            break;
        case 2:
            break;
    }
    if (IsGameFlagSet(FLAG_TUTORIAL_AREA0_DOOR_1_UNLOCKED))
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
    if (IsGameFlagSet(FLAG_TUTORIAL_END_REQUESTED) && g_drawBufferIndex != 0) {
        StartScreenFade(FADE_DIM_TO_BLACK, 0);
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        g_discRequestFlags &= ~(DISC_SEEKING | DISC_DRIVE_BUSY);
        ResetAllMessageBoxes(1);
        SetControllerRepeatRates(15, 1);
        g_mainFlowStateAll = 2;
        RestartCurrentTask(MainFlowTaskLoop);
    }
}
