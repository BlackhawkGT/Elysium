#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_dispatch.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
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
#include "main_resource_bits.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "spawn_group_queries.h"
#include "stage_area_preparation.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern SmallEntityFunc g_mandaRuinsASpawnerVariant3Steps[];

extern SmallEntityFunc g_mandaRuinsASpawnerStates[];

extern SmallEntityFunc g_mandaRuinsASpawnerVariants[];

/* 0x800FFF5C */
void MandaRuinsASpawner_SpawnGroupByAmbushFlag(SmallEntity *self)
{
    if (!IsGameFlagSet(FLAG_MANDA_RUINS_A_MIRUMIJEE_AMBUSH_DONE)) {
        SpawnTriggerGroup(2);
        self->step = 1;
        return;
    }
    SpawnTriggerGroup(3);
    RemoveSmallEntity(self);
}

/* 0x800FF904 */
void MandaRuinsASpawner_StartWaveByProgress(SmallEntity *self)
{
    int flagSet;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    flagSet = IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED);
    if (flagSet == 0 && g_storyProgress <= 4) {
        flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_CARD_KEY);
        if (flagSet == 0) {
            flagSet = IsGameFlagSet(0x5a0);
            if (flagSet != 0) {
                SpawnTriggerGroup(0);
            }
            flagSet = IsGameFlagSet(FLAG_MANDA_RUINS_A_FIRST_WAVE_DEFEATED);
            if (flagSet == 0) {
                self->step = 1;
                return;
            }
        }
        RemoveSmallEntity(self);
    } else {
        ClearStageFlag(STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED);
        ClearStageFlag(STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED);
        ClearStageFlag(STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED);
        SpawnTriggerGroup(4);
        data->extra.actors.waveRow = 2;
        self->step = 2;
    }
}

/* 0x800E74B0 */
void SetupMandaRuinsA(void)
{
    g_actorTypes = g_mandaRuinsAActorTypes;
    g_modelTypes = g_mandaRuinsAModelTypes;
    g_objectTypes = g_mandaRuinsAObjectTypes;
    g_unitTypes = g_mandaRuinsAUnitTypes;
    g_smallTypes = g_mandaRuinsASmallTypes;
    g_stageSpawnTriggers = g_mandaRuinsASpawnTriggers;
    g_stageSpawnGroups = g_mandaRuinsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_mandaRuinsAAreaSignals;
    g_stagePaletteFades = g_mandaRuinsAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_mandaRuinsAEventScenes;
    g_stageVoiceClips = g_mandaRuinsAVoiceClips;
    g_stageVoiceClipsHigh = g_mandaRuinsAVoiceClipsHigh;
    SetupStageAudio(MUSIC_MANDA_RUINS, 1);
    g_stageMapDrawer = DrawMapMandaRuins;
    g_minimapDrawer = DrawMinimapMandaRuins;
}

/* 0x800E75C8 */
void EnterMandaRuinsA_Area(int mode)
{
    LoadMapRenderHeader(&g_stageMapTileTextures, g_stageFogLevels,
                        &g_stageAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stageBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stageAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stageAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareMandaRuinsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stageAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

void EnterMotherZoneF_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneFStageMapTileTextures, g_stageFogLevels,
                        &g_motherZoneFStageAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneFStageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneFStageBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneFStageAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneFStageAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneFStageAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E76F8 */
void PrepareMandaRuinsA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    if (g_currentArea == 0)
        SetGameFlag(FLAG_MANDA_RUINS_A_AREA0_VISITED);
}

/* 0x800E7744 */
void UpdateCalbaniaBaseFront(void)
{
    g_stageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
}

void UpdateStage53(void)
{
    g_stage53StageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
}

void UpdateMandaRuinsA(void)
{
    g_mandaRuinsAStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
}

void UpdateKimotomaB(void)
{
    g_kimotomaBStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
}

/* 0x800FFFB0 */
void MandaRuinsASpawner_WaitForPlayerPastZ(SmallEntity *self)
{
    if (g_player.position.components.z.parts.units < 640) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800FF8C8 */
void MandaRuinsASpawner_Variant0(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsASpawnerVariant0Steps, step)(self);
}

/* 0x800FFC3C */
void SpawnInmiiFromAlternatingSpots(SmallEntity *spawner)
{
    MandaInmiiSpawnerData *data = (MandaInmiiSpawnerData *)&spawner->data;
    Player *player = &g_player;
    int countdown;
    int flagSet;
    if (g_eventSceneFlags != 0) {
        return;
    }
    switch (spawner->step) {
        case 0:
            if (player->position.components.x.parts.units > 768) {
                data->row = 0;
            } else {
                data->row = 1;
            }
            data->timers[0] = 30;
            data->timers[1] = 30;
            data->timers[2] = 30;
            data->spots[0] = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 1U;
            data->spots[1] = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 1U;
            data->spots[2] = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 1U;
            spawner->step = 1;
            ENTITY_RESET_PHASE(spawner);
        case 1:
            flagSet = IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED);
            if (flagSet == 0) {
                if (spawner->phase == 0) {
                    spawner->phase = 1;
                    SpawnTriggerGroup(5);
                }
            } else {
                countdown = data->timers[0] - 1;
                data->timers[0] = countdown;
                if ((signed char)countdown == 0) {
                    SpawnInmiiAt(&g_mandaRuinsAInmiiSpots0[data->row * 2 + data->spots[0]]);
                    data->timers[0] = 30;
                    data->spots[0] ^= 1;
                }
            }
            countdown = data->timers[2] - 1;
            data->timers[2] = countdown;
            if ((signed char)countdown == 0) {
                SpawnInmiiAt(&g_mandaRuinsAInmiiSpots2[data->row * 2 + data->spots[2]]);
                data->timers[2] = 30;
                data->spots[2] ^= 1;
            }
            break;
    }
    countdown = data->timers[1] - 1;
    data->timers[1] = countdown;
    if ((signed char)countdown == 0) {
        SpawnInmiiAt(&g_mandaRuinsAInmiiSpots1[data->row * 2 + data->spots[1]]);
        data->timers[1] = 30;
        data->spots[1] ^= 1;
    }
}

/* 0x800FFFD8 */
void MandaRuinsASpawner_DropMirumijeesAroundPlayer(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    Player *player = &g_player;
    uint32_t nextSeed;
    uint32_t seed;
    int angleOffset;
    int heading;
    Actor *actor;
    int x;
    int z;
    LongVector fromPlayer;
    switch (self->phase) {
        case 0:
            data->timer2Data.signals.signal = 8;
            self->position.x = player->position.components.x.parts.units;
            self->position.z = 0;
            ENTITY_START_PHASE(self, 1);
            SetGameFlag(FLAG_MANDA_RUINS_A_MIRUMIJEE_AMBUSH_DONE);
        case 1:
            x = player->position.components.x.value;
            z = player->position.components.z.value;
            heading = (int16_t)player->rotation.heading - 256;
            nextSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            angleOffset = nextSeed & 0x1ff;
            seed = ((nextSeed * 2 + (nextSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            g_randomSeed = seed;
            RotateVectorY(&fromPlayer, heading + angleOffset, 0, 0, -g_mandaRuinsASpawnDistances[seed & 0xf]);
            x += fromPlayer.x;
            z += fromPlayer.z;
            if (x < -0x2000000) {
                x = -0x2000000;
            }
            if (x > 0x2000000) {
                x = 0x2000000;
            }
            if (z < -0x2000000) {
                z = -0x2000000;
            }
            if (z > 0x2000000) {
                z = 0x2000000;
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 3;
                actor->type = 0x2a;
                actor->subtype = 0;
                actor->variant = 3;
                actor->position.components.x.value = x;
                actor->spawnFlags |= 2;
                actor->position.components.y.value = -0x5800000;
                actor->position.components.z.value = z;
                actor->rotation.heading =
                    (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & ANGLE_MASK;
                TrackCountingSpawn(actor, 0x28 - data->timer2Data.signals.signal);
            }
            data->timer2Data.signals.waitTimer =
                ((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 1) + 1;
            ENTITY_START_PHASE(self, 2);
            if (--data->timer2Data.signals.signal == 0) {
                RemoveSmallEntity(self);
                return;
            }
        case 2:
            if (--data->timer2Data.signals.waitTimer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
    }
}

/* 0x800FFF20 */
void MandaRuinsASpawner_Variant3(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsASpawnerVariant3Steps, step)(self);
}

/* 0x800FF814 */
void UpdateMandaRuinsASpawner(SmallEntity *self)
{
    g_mandaRuinsASpawnerStates[self->state](self);
}

/* 0x800FF850 */
void MandaRuinsASpawner_Init(SmallEntity *self)
{
    ZeroWordRange(&self->data, &self->data.words[1]);
    ENTITY_START_STATE(self, 1);
    MandaRuinsASpawner_RunVariant(self);
}

/* 0x800FF9C8 */
void MandaRuinsASpawner_WaitForFirstWaveDefeated(SmallEntity *self)
{
    if (GetTriggerGroupAlive() == 0) {
        SetGameFlag(FLAG_MANDA_RUINS_A_FIRST_WAVE_DEFEATED);
        RemoveSmallEntity(self);
    }
}

/* 0x800FFA04 */
void SpawnJakkoKind2AtRandomSpots(SmallEntity *self)
{
    int flagSet;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    if (g_eventSceneFlags != 0) {
        return;
    }
    if (g_dialogueEvent.active != 0) {
        return;
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED);
    if (flagSet != 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED);
        if (--data->extra.actors.waveRow == 0) {
            RemoveSmallEntity(self);
            return;
        }
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED);
    if (flagSet != 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED);
        if (--data->extra.actors.waveRow == 0) {
            RemoveSmallEntity(self);
            return;
        }
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED);
    if (flagSet == 0) {
        return;
    }
    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED);
    if (--data->extra.actors.waveRow != 0) {
        return;
    }
    RemoveSmallEntity(self);
}

/* 0x800FF88C */
void MandaRuinsASpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsASpawnerVariants, variant)(self);
}

/* 0x800E7B08 */
void UpdateMandaRuinsA_Area4_Story4(StageEventState *state)
{
    unsigned step = state->step;
    switch (step) {
        case 0:
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            state->step++;
        case 1:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_A_DOOR_2_UNLOCKED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step++;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F24 */
void UpdateMandaRuinsA_Area4_Story5To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F94 */
void UpdateMandaRuinsA_Area5_Story5To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7BA0 */
void UpdateMandaRuinsA_Area5_Story4(StageEventState *state)
{
    unsigned step = state->step;

    switch (step) {
        case 0:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_A_SCENE_0B_SEEN)) {
                state->step = 2;
            } else {
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_CARD_KEY) && g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                    SetGameFlag(FLAG_MANDA_RUINS_A_SCENE_0B_SEEN);
                    SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                    StartEventScene(EVENT_SCENE_MANDA_RUINS_0B);
                    state->step = 1;
                    return;
                }
            }
            break;
        case 1:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_A_BOLA_DEFEATED)) {
                StartEventScene(EVENT_SCENE_MANDA_RUINS_0C);
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 2;
                return;
            }
            break;
    }

    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C98 */
void UpdateMandaRuinsA_Area0_Story5To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute, 2);
        ++state->step;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E779C */
void UpdateMandaRuinsA_Area0_Story4(StageEventState *state)
{
    unsigned step = state->step;

    switch (step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED))
                SpawnStageEntities(g_mandaRuinsAFirstMessageTrigger, 1);
            else
                SpawnStageEntities(g_mandaRuinsASecondMessageTrigger, 1);

            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED)) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute,
                                 2);
                state->step = 2;
            } else {
                state->step = 1;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED)) {
                StartEventScene(EVENT_SCENE_MANDA_RUINS_0F);
                state->phase = 3;
            }
            break;
    }

    if (state->subStep == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_A_DOOR_1_UNLOCKED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->subStep = 1;
    }
    if (state->phase == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_A_DOOR_2_UNLOCKED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->phase = 1;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7EC4 */
void MandaRuinsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7EF4 */
void MandaRuinsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7E94 */
void MandaRuinsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C90 */
void MandaRuinsA_DoNothing(StageEventState *state)
{
}

/* 0x800E7FFC */
void MandaRuinsA_DoNothing2(StageEventState *state)
{
}

/* 0x800FFF18 */
void MandaRuinsA_DoNothing4(SmallEntity *self)
{
}

/* 0x800E7A78 */
void MandaRuins_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AA8 */
void MandaRuins_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AD8 */
void MandaRuins_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
