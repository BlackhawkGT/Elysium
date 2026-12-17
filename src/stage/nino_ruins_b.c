#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_camera.h"
#include "audio_reverb.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "nino_ruins_stage.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_b_ambush.h"
#include "nino_ruins_currents.h"
#include "player_struct.h"
#include "stage_event_reset.h"
#include "sound_names.h"
#include "nino_ruins_map.h"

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
