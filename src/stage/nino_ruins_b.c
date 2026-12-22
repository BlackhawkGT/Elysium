#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_reverb.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "message_ids.h"
#include "nino_ruins_b_ambush.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_currents.h"
#include "nino_ruins_map.h"
#include "nino_ruins_stage.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E7074 */
void SetupNinoRuinsB(void)
{
    g_actorTypes = g_ninoRuinsBActorTypes;
    g_modelTypes = g_ninoRuinsBModelTypes;
    g_objectTypes = g_ninoRuinsBObjectTypes;
    g_unitTypes = g_ninoRuinsBUnitTypes;
    g_smallTypes = g_ninoRuinsBSmallTypes;
    g_stageSpawnTriggers = g_ninoRuinsBSpawnTriggers;
    g_stageSpawnGroups = g_ninoRuinsBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_ninoRuinsBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_ninoRuinsBEventScenes;
    g_stageVoiceClips = g_ninoRuinsBVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRuinsBVoiceClipsHigh;
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) && g_currentArea != 13) {
        SetupStageAudio(MUSIC_NINO_RUINS, 0xC1);
        ApplyReverbPreset(2);
    } else
        SetupStageAudio(MUSIC_NINO_RUINS, 0x81);
    g_stageMapDrawer = DrawMapNinoRuins_NinoRuinsB;
    g_minimapDrawer = DrawMinimapNinoRuins_NinoRuinsB;
}

/* 0x800F6940 */
void RunNinoRuinsBBubblesAndAmbush(SmallEntity *self)
{
    StageEventState *state = &g_stageEventEntityTable.event;
    NinoRuinsCurrentData *data = NINO_RUINS_CURRENT_DATA(self);
    uint32_t seed;
    uint32_t index;
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) != 0 && data->timer <= data->bubbleFrames) {
        SpawnUnderwaterBubblesFromPlacement(
            g_ninoRuinsBUnderwaterBubblePlacements[g_gameplayState.location.bytes.area] + data->bubbleIndex);
        if (data->timer == 0) {
            seed = NEXT_RANDOM2();
            data->timer = (seed & 0x3f) + 64;
            seed = g_randomSeed = NEXT_RANDOM_SEED2(seed);
            index = seed % g_ninoRuinsBUnderwaterBubblePlacementCounts[g_gameplayState.location.bytes.area];
            data->bubbleIndex = index;
            data->bubbleFrames =
                g_ninoRuinsBUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][index].delay +
                ((g_randomSeed = NEXT_RANDOM_SEED2(seed)) & 0xf);
        }
    }
    if (g_gameplayState.location.bytes.area == 5) {
        switch (self->step) {
            case 0:
                if ((signed char)state->entities[1].header->spawn.settings.spawnSetting != 0) {
                    SpawnCountingGroup(4);
                    self->step = 1;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() != 0) {
                    OpenMessageBox(0, g_loadedMessages, MESSAGE_NINO_RUINS_B_SURROUNDED);
                    state->entities[2].header->spawn.settings.spawnSetting = 1;
                    state->entities[3].header->spawn.settings.spawnSetting = 1;
                    self->step = 2;
                } else {
                    self->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0) {
                    OpenMessageBox(0, g_loadedMessages, MESSAGE_NINO_RUINS_B_ARE_YOU_ALL_RIGHT);
                    state->entities[2].header->spawn.settings.spawnSetting = 0;
                    state->entities[3].header->spawn.settings.spawnSetting = 0;
                    self->step = 3;
                }
                break;
        }
    }
    self->spawn.settings.spawnSetting4 = GetCountingGroupAlive();
    data->timer--;
    if (data->timer < 0) {
        data->timer = 0;
        data->bubbleFrames = 0;
    }
}

/* 0x800E7404 */
void UpdateNinoRuinsB(void)
{
    g_ninoRuinsBAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventEntityTable.event);
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) != 0 && g_gameplayState.location.bytes.area != 13) {
        switch (g_stageEventEntityTable.event.subPhase) {
            case 0:
                SpawnStageEntities(g_ninoRuinsBUnderwaterEntities, 2);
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

/* 0x800E71BC */
void EnterNinoRuinsB_Area(int mode)
{
    LoadMapRenderHeader(&g_ninoRuinsBMapTileTextures, g_ninoRuinsBFogLevels,
                        &g_ninoRuinsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoRuinsBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoRuinsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoRuinsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoRuinsBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoRuinsB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_ninoRuinsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E72EC */
void PrepareNinoRuinsB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    switch (g_gameplayState.location.bytes.area) {
        case 4:
            if (IsGameFlagSet(FLAG_NINO_RUINS_B_AREA4_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[59 - g_mapCellMinX + g_mapCellCountX * (60 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 10:
            if (IsGameFlagSet(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[63 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute, 1);
            }
            break;
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) != 0 && g_gameplayState.location.bytes.area != 0xd) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x90)); /* PS1 wrap */
    }
}

/* 0x800E7598 */
void UpdateNinoRuinsB_Area2(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(1);
        state->step++;
    }
}

/* 0x800E75FC */
void UpdateNinoRuinsB_Area4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_AREA4_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_B_AREA4_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) != 0) {
            SpawnTriggerGroup(3);
            state->step++;
        } else {
            SpawnTriggerGroup(2);
            state->step++;
        }
    }
}

/* 0x800E7534 */
void NinoRuinsB_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E75E0 */
void NinoRuinsB_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7728 */
void NinoRuinsB_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7744 */
void NinoRuinsB_UpdateAreaDefault4(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7760 */
void NinoRuinsB_UpdateAreaDefault5(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E777C */
void NinoRuinsB_UpdateAreaDefault6(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7868 */
void NinoRuinsB_UpdateAreaDefault7(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7884 */
void NinoRuinsB_UpdateAreaDefault8(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E78A0 */
void NinoRuinsB_UpdateAreaDefault9(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E76CC */
void UpdateNinoRuinsB_Area5(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED)) {
            SpawnTriggerGroup(6);
            state->step++;
            return;
        }
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7798 */
void UpdateNinoRuinsB_Area10(StageEventState *state)
{
    if (!IsGameFlagSet(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED)) {
        if ((int16_t)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED)) {
            SpawnTriggerGroup(8);
            state->step++;
            return;
        }
        SpawnTriggerGroup(7);
        state->step++;
    }
}

extern SmallEntityFunc g_ninoRuinsBEnvironmentStates[];

/* 0x800F67F4 */
void UpdateNinoRuinsBEnvironment(SmallEntity *self)
{
    g_ninoRuinsBEnvironmentStates[self->state](self);
}
