#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_reverb.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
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
#include "main_disc.h"
#include "main_resource_bits.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "nino_ruins_currents.h"
#include "nino_ruins_map.h"
#include "nino_ruins_stage.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_scene_state.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F7F78 */
void SpawnNinoRuinsCEntities(SmallEntity *spawner)
{
    EntityBody *firstEntity;
    EntityBody *secondEntity;

    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    switch (g_currentArea) {
        case 2:
            firstEntity = SpawnStageEntity(g_ninoRuinsCArea2WeightSwitch);
            secondEntity = SpawnStageEntity(g_ninoRuinsCArea2WeightSwitch + 1);
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA2_SWITCH_DOWN) != 0) {
                secondEntity->variant |= 0x80;
                secondEntity->position = firstEntity->position;
                secondEntity->velocity.y = 16;
                secondEntity->position.components.y.parts.units += -32;
            }
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) != 0) {
                secondEntity->spawn.settings.spawnSetting3 = 1;
                break;
            }
            spawner->position.x = 512;
            spawner->position.y = 0;
            spawner->position.z = 1536;
            spawner->spawn.values.spawnValue = -0x580;
            spawner->spawn.values.spawnValue2 = 0x400;
            break;
        case 8:
            firstEntity = SpawnStageEntity(g_ninoRuinsCArea8Crates);
            secondEntity = SpawnStageEntity(g_ninoRuinsCArea8Crates + 1);
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) != 0) {
                firstEntity->spawn.settings.spawnSetting3 = 1;
                secondEntity->spawn.settings.spawnSetting3 = 1;
            }
            break;
        case 13:
            firstEntity = SpawnStageEntity(g_ninoRuinsCArea13WeightSwitch);
            secondEntity = SpawnStageEntity(g_ninoRuinsCArea13WeightSwitch + 1);
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA13_SWITCH_DOWN) != 0) {
                secondEntity->variant |= 0x80;
                secondEntity->position = firstEntity->position;
                secondEntity->velocity.y = 16;
                secondEntity->position.components.y.parts.units += -32;
            }
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) != 0) {
                secondEntity->spawn.settings.spawnSetting3 = 1;
                break;
            }
            spawner->position.y = 0;
            spawner->position.x = 512;
            spawner->position.z = 512;
            spawner->spawn.values.spawnValue = -0x580;
            spawner->spawn.values.spawnValue2 = 0x400;
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

/* 0x800E70C8 */
void SetupNinoRuinsC(void)
{
    g_actorTypes = g_ninoRuinsCActorTypes;
    g_modelTypes = g_ninoRuinsCModelTypes;
    g_objectTypes = g_ninoRuinsCObjectTypes;
    g_unitTypes = g_ninoRuinsCUnitTypes;
    g_smallTypes = g_ninoRuinsCSmallTypes;
    g_stageSpawnTriggers = g_ninoRuinsCSpawnTriggers;
    g_stageSpawnGroups = g_ninoRuinsCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_ninoRuinsCPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_ninoRuinsCEventScenes;
    g_stageVoiceClips = g_ninoRuinsCVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRuinsCVoiceClipsHigh;
    if (!IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) && g_currentArea != 15) {
        SetupStageAudio(MUSIC_NINO_RUINS, 0xC1);
        ApplyReverbPreset(2);
    } else
        SetupStageAudio(MUSIC_NINO_RUINS, 0x81);
    g_stageMapDrawer = DrawMapNinoRuins;
    g_minimapDrawer = DrawMinimapNinoRuins;
}

/* 0x800F84F8 */
void SpawnUnderwaterBubblesAt(BubblePlacement *placement, signed char thrown)
{
    Model *model;
    uint32_t speed;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 0x48;
        model->subtype = 0;
        model->variant = 0;
        model->spawnFlags |= 6;
        model->position.components.x.parts.units = placement->x;
        model->position.components.y.parts.units = placement->y;
        model->position.components.z.parts.units = placement->z;
        model->rotation.heading = (int32_t)((uint32_t)(uint8_t)placement->heading << 24) >> 18;
        model->rotation.roll = 0;
        if (thrown != 0) {
            speed = placement->speed;
            model->rotation.pitch = -384;
            model->velocity.z = -((speed - (NEXT_RANDOM2() & 0x3f)) << 3);
            model->spawn.settings.spawnSetting = placement->setting + 0x20;
            model->spawn.settings.spawnSetting2 = 0x18;
            model->spawn.settings.spawnSetting3 = 7;
        } else {
            model->velocity.z = -(uint16_t)placement->speed;
            model->rotation.pitch = 0;
            model->spawn.settings.spawnSetting = placement->setting;
            model->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 0xf) + 16;
            model->spawn.settings.spawnSetting3 = (NEXT_RANDOM2() & 3) + 4;
        }
    }
}

/* 0x800E74B0 */
void UpdateNinoRuinsC(void)
{
    g_ninoRuinsCAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventEntityTable.event);
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) == 0 && g_gameplayState.location.bytes.area != 0xf) {
        switch (g_stageEventEntityTable.event.subPhase) {
            case 0:
                SpawnStageEntities(g_ninoRuinsCUnderwaterEntities, 2);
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

/* 0x800E7210 */
void EnterNinoRuinsC_Area(int mode)
{
    LoadMapRenderHeader(&g_ninoRuinsCMapTileTextures, g_ninoRuinsCFogLevels,
                        &g_ninoRuinsCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoRuinsCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoRuinsCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoRuinsCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoRuinsCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoRuinsC_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_ninoRuinsCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E7340 */
void PrepareNinoRuinsC_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    switch (g_gameplayState.location.bytes.area) {
        case 2:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 5:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (68 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 9:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[66 - g_mapCellMinX + g_mapCellCountX * (64 - g_mapCellMinZ)].attribute, 1);
            }
            break;
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) == 0 && g_gameplayState.location.bytes.area != 0xf) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x91)); /* PS1 wrap */
    }
}

/* 0x800F815C */
void RunNinoRuinsCCurrentsAndBubbles(SmallEntity *self)
{
    ShortVector playerPoint;
    Player *player;
    StageEventState *event = &g_stageEventEntityTable.event;
    int bubbles;
    uint32_t seed;
    uint32_t index;
    NinoRuinsCurrentData *data = NINO_RUINS_CURRENT_DATA(self);
    int r;
    int radius;

    if (!IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
        switch (g_gameplayState.location.bytes.area) {
            case 2:
            case 13:
                if (self->phase == 0) {
                    event->entities[2].body->spawn.settings.spawnSetting = 2;
                    self->phase++;
                }
                if ((signed char)event->entities[1].body->spawn.settings.spawnSetting == 0) {
                    if (data->soundTimer == 0) {
                        PlaySoundAtShortPosition(SOUND_NINO_RUINS_CURRENT, &self->position.x);
                        data->soundTimer = 20;
                        self->phase++;
                    }
                    data->soundTimer--;
                    player = &g_player;
                    playerPoint.x = player->position.components.x.parts.units;
                    playerPoint.y = player->position.components.y.parts.units;
                    playerPoint.z = player->position.components.z.parts.units;
                    r = GetDistanceXZShort(&playerPoint.x, &self->position.x);
                    radius = self->spawn.values.spawnValue2;
                    if (r < radius) {
                        player->beingPulled = 1;
                        player->pullCenter.x = self->position.x;
                        player->pullCenter.y = self->position.y;
                        player->pullCenter.z = self->position.z;
                        player->pullStrength = self->spawn.values.spawnValue;
                        player->pullRadius = radius;
                    }
                    bubbles = 1;
                    do {
                        SpawnUnderwaterBubblesAt(
                            &g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area]
                                                                   [data->bubbleIndex],
                            1);
                        data->bubbleIndex++;
                        bubbles--;
                        if (data->bubbleIndex == 8) {
                            data->bubbleIndex = 0;
                        }
                    } while (bubbles != 0);
                    data->timer--;
                    if (data->timer < 0) {
                        data->timer = 0;
                        data->bubbleFrames = 0;
                    }
                    return;
                }
                if (self->subPhase == 0) {
                    SetGameFlag(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN);
                    self->subPhase = 1;
                }
                data->soundTimer = 0;
        }
        if (data->timer <= data->bubbleFrames) {
            SpawnUnderwaterBubblesAt(
                &g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][data->bubbleIndex], 0);
            if (data->timer == 0) {
                seed = NEXT_RANDOM2();
                data->timer = (seed & 0x3f) + 64;
                seed = g_randomSeed = NEXT_RANDOM_SEED2(seed);
                index = seed % g_ninoRuinsCUnderwaterBubblePlacementCounts[g_gameplayState.location.bytes.area];
                data->bubbleIndex = index;
                data->bubbleFrames =
                    g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][index].delay +
                    ((g_randomSeed = NEXT_RANDOM_SEED2(seed)) & 0xf);
            }
        }
    } else {
        switch (g_gameplayState.location.bytes.area) {
            case 2:
            case 13:
                if (self->phase == 0) {
                    event->entities[2].body->spawn.settings.spawnSetting = 2;
                    self->phase++;
                }
        }
    }
    data->timer--;
    if (data->timer < 0) {
        data->timer = 0;
        data->bubbleFrames = 0;
    }
}

/* 0x800E7C7C */
void UpdateNinoRuinsC_Area14_Story10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(8);
        state->step++;
    }
}

/* 0x800E8134 */
void UpdateNinoRuinsC_Area14_Story11To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(8);
        state->step++;
    }
}

/* 0x800E7E44 */
void UpdateNinoRuinsC_Area4_Story11To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(2);
        state->step++;
    }
}

/* 0x800E77C4 */
void UpdateNinoRuinsC_Area4_Story10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(2);
        if (!IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED))
            SetGameFlag(FLAG_NINO_RUINS_C_REAVERBOT_WARNING_SHOWN);
        ++state->step;
    }
}

/* 0x800E78E0 */
void UpdateNinoRuinsC_Area6(StageEventState *state)
{
    Model *key;
    switch (state->step) {
        case 0:
            state->step++;
            break;
        case 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_WATER_KEY_1) != 0) {
                state->step = 5;
                return;
            }
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_KEY_SPOTTED) != 0) {
                key = CreateStageModel();
                if (key != 0) {
                    key->flags = ENTITY_ACTIVE;
                    key->spawnFlags |= 2;
                    key->type = 0x40;
                    key->subtype = 0;
                    key->variant = 1;
                    key->statsRow = 0;
                    key->rotation.roll = 0;
                    key->rotation.pitch = 0;
                    key->rotation.heading = 0;
                    key->position.components.x.value = 0;
                    key->position.components.y.value = -0x100000;
                    key->position.components.z.value = 0;
                    key->spawn.settings.spawnSetting = 1;
                    key->spawn.values.spawnValue2 = ITEM_FLAG_BASE + ITEM_WATER_KEY_1;
                    state->step = 6;
                    return;
                }
                state->step = 7;
                return;
            }
            if (g_eventSceneFlags != 0) {
                return;
            }
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_SCENE_5F_SEEN) == 0) {
                StartEventScene(EVENT_SCENE_NINO_RUINS_5F);
                SetGameFlag(FLAG_NINO_RUINS_C_SCENE_5F_SEEN);
                state->step++;
                return;
            }
            state->step++;
            break;
        case 2:
            ClearStageFlag(STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_1_DEFEATED);
            ClearStageFlag(STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_2_DEFEATED);
            ClearStageFlag(STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_3_DEFEATED);
            SpawnCountingGroup(4);
            state->step++;
            break;
        case 3:
            if (GetCountingGroupAlive() == 0) {
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, MESSAGE_NINO_RUINS_C_KEY_ON_SCANNER);
                SetGameFlag(FLAG_NINO_RUINS_C_KEY_SPOTTED);
                state->step++;
            }
            break;
        case 4:
            break;
    }
}

/* 0x800E7BC8 */
void UpdateNinoRuinsC_Area13_Story10(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
                SpawnTriggerGroup(10);
                state->step = 2;
                return;
            }
            SpawnTriggerGroup(7);
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN) && g_playerPosX.parts.units > -672) {
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, MESSAGE_NINO_RUINS_C_STRONG_CURRENT);
                SetGameFlag(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN);
                return;
            }
            break;
    }
}

/* 0x800E7D44 */
void UpdateNinoRuinsC_Area2_Story11To20(StageEventState *state)
{
    unsigned cellIndex;
    uint32_t mapPieceLife;
    if (!IsGameFlagSet(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED)) {
        cellIndex = g_mapCellCountX * (63 - g_mapCellMinZ) + 60;
        cellIndex -= g_mapCellMinX;
        mapPieceLife = GetMapPieceLife(g_mapCells[cellIndex].attribute);
        if ((short)mapPieceLife < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
            SpawnTriggerGroup(9);
            state->step = 2;
        } else {
            SpawnTriggerGroup(1);
            state->step = 1;
        }
        state->step++;
    }
}

/* 0x800E7640 */
void UpdateNinoRuinsC_Area2_Story10(StageEventState *state)
{
    unsigned cellIndex;
    uint32_t mapPieceLife;
    if (!IsGameFlagSet(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED)) {
        cellIndex = g_mapCellCountX * (63 - g_mapCellMinZ) + 60;
        cellIndex -= g_mapCellMinX;
        mapPieceLife = GetMapPieceLife(g_mapCells[cellIndex].attribute);
        if ((short)mapPieceLife < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED);
        }
    }
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
                SpawnTriggerGroup(9);
                state->step = 2;
                return;
            }
            SpawnTriggerGroup(1);
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN) && g_playerPosZ.parts.units > 352) {
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, MESSAGE_NINO_RUINS_C_STRONG_CURRENT);
                SetGameFlag(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN);
            }
            if (!IsGameFlagSet(FLAG_NINO_RUINS_C_REAVERBOT_WARNING_SHOWN) && g_playerPosZ.parts.units > 1536) {
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, MESSAGE_NINO_RUINS_C_FOUR_REAVERBOTS_AHEAD);
                SetGameFlag(FLAG_NINO_RUINS_C_REAVERBOT_WARNING_SHOWN);
                return;
            }
            break;
        case 2:
            return;
    }
}

/* 0x800E7824 */
void UpdateNinoRuinsC_Area5_Story10(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(3);
        state->step++;
    }
}

/* 0x800E7E8C */
void UpdateNinoRuinsC_Area5_Story11To20(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(3);
        state->step++;
    }
}

/* 0x800E7AB8 */
void UpdateNinoRuinsC_Area9_Story10(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (66 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(6);
        state->step++;
    }
}

/* 0x800E7FC8 */
void UpdateNinoRuinsC_Area9_Story11To20(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (66 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(6);
        state->step++;
    }
}

/* 0x800E75DC */
void NinoRuinsC_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7F48 */
void NinoRuinsC_UpdateAreaDefault10(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7F64 */
void NinoRuinsC_UpdateAreaDefault11(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E8084 */
void NinoRuinsC_UpdateAreaDefault12(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E80A0 */
void NinoRuinsC_UpdateAreaDefault13(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E80BC */
void NinoRuinsC_UpdateAreaDefault14(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E817C */
void NinoRuinsC_UpdateAreaDefault15(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77A8 */
void NinoRuinsC_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7A54 */
void NinoRuinsC_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7B74 */
void NinoRuinsC_UpdateAreaDefault4(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7B90 */
void NinoRuinsC_UpdateAreaDefault5(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7BAC */
void NinoRuinsC_UpdateAreaDefault6(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7CC4 */
void NinoRuinsC_UpdateAreaDefault7(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7CE0 */
void NinoRuinsC_UpdateAreaDefault8(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7E28 */
void NinoRuinsC_UpdateAreaDefault9(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* The Japanese version starts group 5 without checking the water flag. */
/* 0x800E7A70 */
void UpdateNinoRuinsC_Area8_Story10(StageEventState *state)
{
    if (state->step == 0) {
#if !MML2_REGION_JP
        if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
            SpawnTriggerGroup(11);
            state->step++;
            return;
        }
#endif
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7F80 */
void UpdateNinoRuinsC_Area8_Story11To20(StageEventState *state)
{
    if (state->step == 0) {
#if !MML2_REGION_JP
        if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
            SpawnTriggerGroup(11);
            state->step++;
            return;
        }
#endif
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7CFC */
void UpdateNinoRuinsC_Area1_Story11To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(0);
        state->step++;
    }
}

extern SmallEntityFunc g_ninoRuinsCEnvironmentStates[];

/* 0x800F7F3C */
void UpdateNinoRuinsCEnvironment(SmallEntity *self)
{
    g_ninoRuinsCEnvironmentStates[self->state](self);
}

/* 0x800E80D8 */
CONDITIONAL_DISPATCH(UpdateNinoRuinsC_Area13_Story11To20, FLAG_NINO_RUINS_C_DRAINED, 10, 7)
