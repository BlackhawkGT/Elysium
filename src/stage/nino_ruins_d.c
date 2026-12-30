#include "area_transition.h"
#include "audio_reverb.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_currents.h"
#include "nino_ruins_map.h"
#include "nino_ruins_stage.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E74F8 */
void UpdateNinoRuinsArea1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(0);
        state->step++;
    }
}

/* 0x800E70A4 */
void SetupNinoRuinsD(void)
{
    g_actorTypes = g_ninoRuinsDActorTypes;
    g_modelTypes = g_ninoRuinsDModelTypes;
    g_objectTypes = g_ninoRuinsDObjectTypes;
    g_unitTypes = g_ninoRuinsDUnitTypes;
    g_smallTypes = g_ninoRuinsDSmallTypes;
    g_stageSpawnTriggers = g_ninoRuinsDSpawnTriggers;
    g_stageSpawnGroups = g_ninoRuinsDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_ninoRuinsDPaletteFades;
    g_cellZones = 0;
    ResetSpawners(1);
    g_stageEventScenes = g_ninoRuinsDEventScenes;
    g_stageVoiceClips = g_ninoRuinsDVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRuinsDVoiceClipsHigh;
    if (!IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
        SetupStageAudio(MUSIC_NINO_RUINS, 0xC1);
        ApplyReverbPreset(2);
    } else
        SetupStageAudio(MUSIC_NINO_RUINS, 0x81);
    g_stageMapDrawer = DrawMapNinoRuins;
    g_minimapDrawer = DrawMinimapNinoRuins;
    g_stageSharedValues.area11Ambush = 0;
}

/* 0x800F876C */
void RunNinoRuinsDBubbles(SmallEntity *self)
{
    NinoRuinsCurrentData *data = NINO_RUINS_CURRENT_DATA(self);
    uint32_t seed;
    uint32_t index;
    if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED) == 0 && data->timer <= data->bubbleFrames) {
        SpawnUnderwaterBubblesFromPlacement(
            g_ninoRuinsDUnderwaterBubblePlacements[g_gameplayState.location.bytes.area] + data->bubbleIndex);
        if (data->timer == 0) {
            seed = NEXT_RANDOM2();
            data->timer = (seed & 0x3f) + 64;
            seed = g_randomSeed = NEXT_RANDOM_SEED2(seed);
            index = seed % g_ninoRuinsDUnderwaterBubblePlacementCounts[g_gameplayState.location.bytes.area];
            data->bubbleIndex = index;
            data->bubbleFrames =
                g_ninoRuinsDUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][index].delay +
                ((g_randomSeed = NEXT_RANDOM_SEED2(seed)) & 0xf);
        }
    }
    data->timer--;
    if (data->timer < 0) {
        data->timer = 0;
        data->bubbleFrames = 0;
    }
}

/* 0x800E73CC */
void UpdateNinoRuinsD(void)
{
    g_ninoRuinsDAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventEntityTable.event);
    if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED) == 0) {
        switch (g_stageEventEntityTable.event.subPhase) {
            case 0:
                SpawnStageEntities(g_ninoRuinsDUnderwaterEntities, 2);
                g_stageEventEntityTable.event.subPhase++;
                /* fall through */
            case 1:
                g_ticksPerFrame = UnderwaterFrameTicks(); /* PSP options */
                g_player.underwater = 1;
                break;
        }
    } else {
        switch (g_stageEventEntityTable.event.subPhase) {
            case 0:
                g_ticksPerFrame = 2;
                g_stageEventEntityTable.event.subPhase++;
                g_player.underwater = 0;
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E71E0 */
void EnterNinoRuinsD_Area(int mode)
{
    LoadMapRenderHeader(&g_ninoRuinsDMapTileTextures, g_ninoRuinsDFogLevels,
                        &g_ninoRuinsDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoRuinsDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoRuinsDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoRuinsDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoRuinsDAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoRuinsD_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_ninoRuinsDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E7310 */
void PrepareNinoRuinsD_Area(void)
{
    unsigned cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_gameplayState.location.bytes.area == 5) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED) != 0) {
            cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 65;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED) == 0) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x92)); /* PS1 wrap */
    }
}

/* 0x800E7788 */
void UpdateNinoRuinsD_Area8(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(8);
        if (!IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnStageEntities(g_ninoRuinsDArea8Fish, 8);
        }
        state->step++;
    }
}

/* 0x800E7898 */
void UpdateNinoRuinsD_Area11(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
                SpawnStageEntities(g_ninoRuinsDMandomantalAndFish, 17);
                g_stageSharedValues.area11Ambush = 1;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
                state->step = 1;
                return;
            }
            state->step = 3;
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                PlaySoundAlways(MUSIC_NINO_RUINS_MANDOMANTAL);
                state->step++;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
                return;
            }
            break;
    }
}

/* 0x800E772C */
void UpdateNinoRuinsD_Area7(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED))
            SpawnStageEntities(g_ninoRuinsDArea7Fish, 4);
        ++state->step;
    }
}

/* 0x800E7808 */
void UpdateNinoRuinsD_Area10(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (g_stageSharedValues.area11Ambush) {
                state->step = 1;
            } else {
                state->step = 2;
            }
            g_stageSharedValues.area11Ambush = 0;
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                PlaySoundAlways(MUSIC_NINO_RUINS);
                state->step++;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800E798C */
void UpdateNinoRuinsD_Area12(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (g_stageSharedValues.area11Ambush) {
                state->step = 1;
            } else {
                state->step = 2;
            }
            g_stageSharedValues.area11Ambush = 0;
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                PlaySoundAlways(MUSIC_NINO_RUINS);
                state->step++;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* The Japanese version only spawns the first group here. */
/* 0x800E7540 */
void UpdateNinoRuinsD_Area2(StageEventState *state)
{
    if (state->step == 0) {
#if MML2_REGION_US
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(9);
            state->step++;
            return;
        }
#endif
        SpawnTriggerGroup(1);
#if MML2_REGION_US
        SpawnStageEntities(g_ninoRuinsDArea7Fish, 4);
#endif
        state->step++;
    }
}

/* 0x800E74DC */
void NinoRuinsD_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E75E4 */
void NinoRuinsD_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77EC */
void NinoRuinsD_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7588 */
void UpdateNinoRuinsD_Area3(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(2);
            state->step++;
            return;
        }
        SpawnTriggerGroup(3);
        state->step++;
    }
}

/* 0x800E7600 */
void UpdateNinoRuinsD_Area5(StageEventState *state)
{
    if (!IsGameFlagSet(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED)) {
        if ((int16_t)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(4);
            state->step++;
            return;
        }
        SpawnTriggerGroup(5);
        state->step++;
    }
}

extern SmallEntityFunc g_ninoRuinsDEnvironmentStates[];

/* 0x800F8668 */
void UpdateNinoRuinsDEnvironment(SmallEntity *self)
{
    g_ninoRuinsDEnvironmentStates[self->state](self);
}

/* 0x800E76D0 */
void UpdateNinoRuinsD_Area6(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(6);
            state->step++;
            return;
        }
        SpawnTriggerGroup(7);
        state->step++;
    }
}
