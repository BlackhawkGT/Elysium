#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_reverb.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "message_ids.h"
#include "nino_ruins_map.h"
#include "nino_ruins_stage.h"
#include "player.h"
#include "player_struct.h"
#include "runtime_stage_records.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E7470 */
void PrepareNinoRuinsA_Area(void)
{
    int i;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    if (g_currentArea == 0)
        SetGameFlag(FLAG_NINO_RUINS_A_AREA0_VISITED);
    for (i = 0; i < 32; ++i)
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E7580 */
void UpdateNinoRuinsA_Area0(StageEventState *state)
{
    switch (state->step) {
        case 0:
            state->step = IsGameFlagSet(FLAG_SECOND_KLAYMOOR_DEFEATED) ? 4 : 1;
            return;
        case 1:
            if (IsGameFlagSet(FLAG_FIRST_KLAYMOOR_DEFEATED) != 0) {
                StartEventScene(EVENT_SCENE_NINO_RUINS_17);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 2;
            }
            return;
        case 2:
            SpawnStageEntities(&g_ninoRuinsAArea5Spawns.klaymoor[1], 1);
            PlaySoundAlways(MUSIC_KLAYMOOR_BATTLE);
            state->step = 3;
            return;
        case 3:
            if (IsGameFlagSet(FLAG_SECOND_KLAYMOOR_DEFEATED) != 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
                StartEventScene(EVENT_SCENE_NINO_RUINS_19);
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 4;
            }
    }
}

/* 0x800E768C */
void UpdateNinoRuinsA_Area1(StageEventState *state)
{
    if (state->step == 0 && IsGameFlagSet(FLAG_FIRST_KLAYMOOR_DEFEATED)) {
        /* Requests disc playback. */
        SetPendingVoiceClipSeek(7);
        state->step = 1;
    }
}

/* 0x800E76E4 */
void UpdateNinoRuinsA_Area3(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_NINO_RUINS_A_KEY_TALK_DONE)) {
            SpawnStageEntities(g_ninoRuinsAArea3Npc, 1);
        }
        state->step = 1;
    }
}

/* 0x800E773C */
void UpdateNinoRuinsA_Area4(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_WATER_KEY_1) && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_WATER_KEY_2))
            return;
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        state->step = 1;
    }
}

/* 0x800E779C */
void UpdateNinoRuinsA_Area5(StageEventState *state)
{
    short speakerPosition[3];

    switch (state->step) {
        case 0:
            state->step = IsGameFlagSet(FLAG_FIRST_KLAYMOOR_DEFEATED) ? 4 : 1;
            return;
        case 1:
            switch (state->subStep) {
                case 0:
                    SpawnStageEntities(&g_ninoRuinsAArea5Spawns.doorKey, 1);
                    state->subStep = 1;
                    /* fall through */
                case 1:
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_SECOND_KEY) && g_dialogueEvent.active == 0) {
                        speakerPosition[0] = g_ninoRuinsAArea5Spawns.doorKey.x;
                        speakerPosition[1] = g_ninoRuinsAArea5Spawns.doorKey.y;
                        speakerPosition[2] = g_ninoRuinsAArea5Spawns.doorKey.z;
                        BeginDialogueAtPosition(speakerPosition, 0, 0, 4, MESSAGE_NINO_RUINS_A_SECOND_KEY_FOUND);
                        state->subStep = 2;
                    }
                    break;
                case 2:
                    if (g_dialogueEvent.active == 0) {
                        SetGameFlag(FLAG_NINO_RUINS_A_KEY_TALK_DONE);
                    }
                    break;
            }
            if (IsGameFlagSet(FLAG_NINO_RUINS_A_KEY_TALK_DONE)) {
                StartEventScene(EVENT_SCENE_NINO_RUINS_15);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 2;
                return;
            }
            break;
        case 2:
            SpawnStageEntities(g_ninoRuinsAArea5Klaymoor, 1);
            PlaySoundAlways(MUSIC_KLAYMOOR_BATTLE);
            state->step = 3;
            /* fall through */
        case 3:
            if (IsGameFlagSet(FLAG_FIRST_KLAYMOOR_DEFEATED)) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
                StartEventScene(EVENT_SCENE_NINO_RUINS_16);
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 4;
            }
            break;
    }
}

/* 0x800E7214 */
void SetupNinoRuinsA(void)
{
    g_actorTypes = g_ninoRuinsAActorTypes;
    g_modelTypes = g_ninoRuinsAModelTypes;
    g_objectTypes = g_ninoRuinsAObjectTypes;
    g_unitTypes = g_ninoRuinsAUnitTypes;
    g_smallTypes = g_ninoRuinsASmallTypes;
    g_stageSpawnTriggers = g_ninoRuinsASpawnTriggers;
    g_stageSpawnGroups = g_ninoRuinsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_ninoRuinsAAreaSignals;
    g_stagePaletteFades = g_ninoRuinsAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_ninoRuinsAEventScenes;
    g_stageVoiceClips = g_ninoRuinsAVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRuinsAVoiceClipsHigh;
    if (g_currentArea == 2)
        SetupStageAudio(MUSIC_NINO_RUINS, 1);
    else
        SetupStageAudio(MUSIC_NONE, 1);
    g_stageMapDrawer = DrawMapNinoRuins;
    g_minimapDrawer = DrawMinimapNinoRuins;
}

/* 0x800E7340 */
void EnterNinoRuinsA_Area(int mode)
{
    LoadMapRenderHeader(&g_ninoRuinsAMapTileTextures, g_ninoRuinsAFogLevels,
                        &g_ninoRuinsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoRuinsABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoRuinsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoRuinsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoRuinsAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoRuinsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_ninoRuinsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E74DC */
void UpdateNinoRuinsA(void)
{
    g_ninoRuinsAAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventEntityTable.event);
    switch (g_stageEventEntityTable.event.subPhase) {
        case 0:
            g_ticksPerFrame = 2;
            g_stageEventEntityTable.event.subPhase++;
            g_player.underwater = 0;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7964 */
void NinoRuinsA_DoNothing(StageEventState *state)
{
}

/* 0x800E796C */
void NinoRuinsA_DoNothing2(StageEventState *state)
{
}

/* 0x800E7974 */
void NinoRuinsA_DoNothing3(StageEventState *state)
{
}

/* 0x800E797C */
void NinoRuinsA_DoNothing4(StageEventState *state)
{
}

/* 0x800E7984 */
void NinoRuinsA_DoNothing5(StageEventState *state)
{
}

/* 0x800E798C */
void NinoRuinsA_DoNothing6(StageEventState *state)
{
}

/* 0x800E76DC */
void NinoRuinsA_DoNothing7(StageEventState *state)
{
}
