#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "defense_platform_spawner_controls.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_dispatch.h"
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
#include "main_resource_bits.h"
#include "main_resource_slots.h"
#include "manda_ruins_b_spawns.h"
#include "manda_ruins_b_steps.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "menu_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
int MandaRuinsBSpawner_SpawnFrongelPair(FrongelPairSpawn *pair);


extern SmallEntityFunc g_mandaRuinsBSpawnerVariant2Steps[];

extern SmallEntityFunc g_mandaRuinsBSpawnerStates[];

extern SmallEntityFunc g_mandaRuinsBSpawnerVariants[];

/* 0x800FEE98 */
void MandaRuinsBSpawner_StartTriggerGroup(SmallEntity *self)
{
    if (self->phase == 0) {
        if (IsGameFlagSet(FLAG_MANDA_RUINS_B_FRONGEL_AMBUSH_DONE) == 0) {
            SpawnTriggerGroup(3);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        }
        SpawnTriggerGroup(4);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (GetTriggerGroup() < 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E78CC */
void ResetStageAreaEvents(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* 0x800FEE04 */
void WaitForPlayerInTriggerAreas(SmallEntity *context)
{
    SmallEntity *self = context;
    Player *player = &g_player;
    if (g_eventScene.flags == 0 && g_dialogueEvent.active == 0) {
        AreaZone *areas = g_mandaRuinsBTriggerArea0;
        if (IsInTriggerArea(player, areas, 0) == 0 && IsInTriggerArea(player, areas + 1, 0) == 0) {
            return;
        }
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800FEF18 */
void MandaRuinsBSpawner_WaitForPlayerPastX(SmallEntity *self)
{
    if (-768 < g_playerPosX.parts.units) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* JP 0x800FE6DC; US 0x800FE6F0 */
void MandaRuinsBSpawner_RespawnFrongels(SmallEntity *self)
{
    SmallSpawnerData *data;
    unsigned spotIndex;
    int countdown;
    uint32_t liveMask;
    uint32_t status;
    uint32_t aliveCount;
    data = SMALL_SPAWNER_DATA(self);
    liveMask = g_actorLiveMask;
    aliveCount = 0;
    status = 0;
    spotIndex = 3;
    do {
        if (data->extra.actorIndices[spotIndex] != 0 &&
            (int)(liveMask << (data->extra.actorIndices[spotIndex] - 1U)) < 0) {
            status |= 1 << spotIndex;
            aliveCount++;
        }
    } while (spotIndex-- > 0);
    switch (self->step) {
        case 0:
            data->timer2Data.signals.waitTimer = status;
            data->timer2Data.group.groupStatus = aliveCount;
            status = ReadAreaSignal(data->timer2Data.signals.waitSignal, 0);
            if ((status & 0x20) != 0) {
                if (aliveCount == 0) {
                    self->step = 1;
                    return;
                }
                if (aliveCount < 4) {
                    SpawnMissingFrongelGroup(data, *(signed char *)&self->spawn.settings.spawnSetting);
                    return;
                }
            } else {
                if (aliveCount == 0) {
                    RaiseAreaSignal(data->timer2Data.signals.waitSignal, 0x40);
                }
            }
            break;
        case 1:
            self->spawn.settings.spawnSetting2 = 1;
            self->step = 2;
            self->phase = 3;
        case 2:
            countdown = self->spawn.settings.spawnSetting2 - 1;
            self->spawn.settings.spawnSetting2 = countdown;
            if ((signed char)countdown == 0) {
                Actor *actor;
                short *spot;
                spotIndex = self->phase;
                spot = g_mandaRuinsBFrongelSpots[data->timer2Data.signals.signal][spotIndex];
                actor = SpawnFrongel(spot[0], spot[1], *(signed char *)&self->spawn.settings.spawnSetting, spotIndex);
                if (actor != 0) {
                    data->extra.actorIndices[spotIndex] = actor->index + -0x1f;
                }
                if (self->phase == 0) {
                    self->step = 0;
                } else {
                    self->phase--;
                }
                self->spawn.settings.spawnSetting2 = g_mandaRuinsBSpawnDelays
                    [(g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0xf];
                return;
            }
            break;
    }
}

/* 0x800FEDC8 */
void MandaRuinsBSpawner_Variant2(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsBSpawnerVariant2Steps, step)(self);
}

/* 0x800FE4B4 */
void UpdateMandaRuinsBSpawner(SmallEntity *self)
{
    g_mandaRuinsBSpawnerStates[self->state](self);
}

/* 0x800FE6A0 */
void MandaRuinsBSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsBSpawnerVariants, variant)(self);
}

/* 0x800E7488 */
void SetupMandaRuinsB(void)
{
    g_actorTypes = g_mandaRuinsBActorTypes;
    g_modelTypes = g_mandaRuinsBModelTypes;
    g_objectTypes = g_mandaRuinsBObjectTypes;
    g_unitTypes = g_mandaRuinsBUnitTypes;
    g_smallTypes = g_mandaRuinsBSmallTypes;
    g_stageSpawnTriggers = g_mandaRuinsBSpawnTriggers;
    g_stageSpawnGroups = g_mandaRuinsBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_mandaRuinsBAreaSignals;
    g_stagePaletteFades = g_mandaRuinsBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_mandaRuinsBEventScenes;
    g_stageVoiceClips = g_mandaRuinsBVoiceClips;
    g_stageVoiceClipsHigh = g_mandaRuinsBVoiceClipsHigh;
    SetupStageAudio(MUSIC_MANDA_RUINS, 1);
    g_stageMapDrawer = DrawMapMandaRuins;
    g_minimapDrawer = DrawMinimapMandaRuins;
}

/* 0x800E75A0 */
void EnterMandaRuinsB_Area(int mode)
{
    LoadMapRenderHeader(&g_mandaRuinsBMapTileTextures, g_mandaRuinsBFogLevels,
                        &g_mandaRuinsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_mandaRuinsBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_mandaRuinsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_mandaRuinsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_mandaRuinsBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareMandaRuinsB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_mandaRuinsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E78A0 */
void UpdateMandaRuinsB(void)
{
    g_mandaRuinsBAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
}

/* 0x800E76D0 */
void PrepareMandaRuinsB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    switch (g_currentArea) {
        case 2:
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA2_BLOCK_DESTROYED))
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            break;
        case 6:
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA6_BLOCK_DESTROYED))
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 2);
            break;
    }
}

/* 0x800FE9A4 */
void SpawnFrongelGroup(SmallSpawnerData *group, int spawnSetting)
{
    Actor *actor;
    unsigned i;
    short *spot;
    spot = g_mandaRuinsBFrongelSpots[group->timer2Data.signals.signal][0];
    i = 3;
    do {
        actor = SpawnFrongel(spot[0], spot[1], spawnSetting, i);
        if (actor != 0) {
            group->extra.actorIndices[i] = actor->index + -0x1f;
        }
        spot += 2;
    } while (i-- > 0);
}

/* 0x800FEA34 */
void SpawnMissingFrongelGroup(SmallSpawnerData *group, int spawnSetting)
{
    uint32_t present;
    Actor *actor;
    unsigned i;
    short *spot;
    spot = g_mandaRuinsBFrongelSpots[group->timer2Data.signals.signal][0];
    present = group->timer2Data.signals.waitTimer;
    i = 3;
    do {
        if ((present >> i & 1) == 0) {
            actor = SpawnFrongel(spot[0], spot[1], spawnSetting, i);
            if (actor != 0) {
                group->extra.actorIndices[i] = actor->index + -0x1f;
            }
        }
        spot += 2;
    } while (i-- > 0);
}

/* 0x800FEF40 */
void MandaRuinsBSpawner_SpawnFrongelsAroundPlayer(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    Player *player = &g_player;
    uint32_t nextSeed;
    Actor *actor;
    int x;
    int z;
    int angle;
    LongVector rotated;
    switch (self->phase) {
        case 0:
            data->timer2Data.signals.signal = 6;
            ENTITY_START_PHASE(self, 1);
            SetGameFlag(FLAG_MANDA_RUINS_B_FRONGEL_AMBUSH_DONE);
        case 1:
            x = player->position.components.x.value;
            z = player->position.components.z.value;
            angle = player->rotation.heading - 256;
            nextSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            angle += nextSeed & 0x1ff;
            g_randomSeed = (nextSeed * 2 + (nextSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            RotateVectorY(&rotated, angle, 0, 0, -g_mandaRuinsBSpawnDistances[g_randomSeed & 0xf]);
            x += rotated.x;
            z += rotated.z;
            if (x < -0x3000000) {
                x = -0x3000000;
            }
            if (x > 0x5000000) {
                x = 0x5000000;
            }
            if (z < -0x4000000) {
                z = -0x4000000;
            }
            if (z > 0x4000000) {
                z = 0x4000000;
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 3;
                actor->type = 0x31;
                actor->subtype = 1;
                actor->variant = 0x10;
                actor->position.components.x.value = x;
                actor->spawnFlags |= 2;
                actor->position.components.y.value = -0x4800000;
                actor->position.components.z.value = z;
                nextSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
                g_randomSeed = nextSeed;
                actor->rotation.heading = nextSeed & ANGLE_MASK;
                TrackCountingSpawn(actor, 0x3f - data->timer2Data.signals.signal);
            }
            data->timer2Data.signals.waitTimer =
                ((g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 1) + 1;
            ENTITY_START_PHASE(self, 2);
            if (--data->timer2Data.signals.signal == 0) {
                ENTITY_START_PHASE(self, 3);
                return;
            }
        case 2:
            if (--data->timer2Data.signals.waitTimer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
    }
    if (GetTriggerGroup() < 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEA1C */
void SpawnRollInCalincaTundra(SmallEntity *spawner)
{
    Actor *roll;
    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    if (g_storyProgress != 0 || IsGameFlagSet(0x5e2) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
    } else if (IsGameFlagSet(0x5e1) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
        SpawnAndPlaceActor(&g_calincaRollSettings, &g_calincaRollSettings.x, &roll);
        if (g_player.position.components.x.parts.units == 13824 &&
            g_player.position.components.z.parts.units == -4864) {
            if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART) != 0) {
                NEXT_RANDOM2();
                switch (g_randomSeed & 3) {
                    case 0:
                        roll->position.components.x.parts.units = -512;
                        roll->position.components.z.parts.units = -3328;
                        roll->rotation.heading = 3328;
                        break;
                    case 1:
                        roll->position.components.x.parts.units = 5735;
                        roll->position.components.z.parts.units = -4867;
                        roll->rotation.heading = 1328;
                        break;
                    case 2:
                        roll->position.components.x.parts.units = 6912;
                        roll->position.components.z.parts.units = -1792;
                        roll->rotation.heading = 0;
                        break;
                    case 3:
                        roll->position.components.x.parts.units = -7680;
                        roll->position.components.z.parts.units = -6912;
                        roll->rotation.heading = ANGLE_225;
                        break;
                }
            } else {
                roll->position.components.x.parts.units = 13680;
                roll->position.components.z.parts.units = -4864;
                roll->rotation.heading = ANGLE_270;
                BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_CALINCA_TUNDRA_A_LETS_HURRY);
            }
        } else if (g_player.position.components.x.parts.units == 12288 &&
                   g_player.position.components.z.parts.units == -2304) {
            roll->position.components.x.parts.units = 12160;
            roll->position.components.z.parts.units = -2304;
            roll->rotation.heading = ANGLE_270;
        }
    }
    ENTITY_START_STATE(spawner, 1);
    SetSpawnerKindsEnabled(2, 0);
    SwitchEncountersByPlayerX(spawner);
}

/* 0x800FE4F0 */
void MandaRuinsBSpawner_Init(SmallEntity *self)
{
    SmallSpawnerData *spawnerData;
    SmallSpawnerData *signalData;
    Unit *unit;
    FrongelPairSpawn *pairs;
    int pairCount;
    int i;
    ZeroWordRange(&self->data, &self->data.words[1]);
    switch (self->variant) {
        case 0:
            signalData = SMALL_SPAWNER_DATA(self);
            signalData->timer2Data.signals.waitSignal = FindAreaSignal(0x20, 0x24, 0);
            signalData->timer2Data.signals.signal = 0;
            break;
        case 1:
            spawnerData = SMALL_SPAWNER_DATA(self);
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) == 0) {
                pairCount = 2;
                pairs = g_mandaRuinsBFrongelPairs;
            } else {
                pairCount = 3;
                pairs = g_mandaRuinsBFrongelPairsLater;
            }
            for (i = 0; i < pairCount; i++) {
                spawnerData->extra.actorIndices[i] = MandaRuinsBSpawner_SpawnFrongelPair(pairs);
                pairs++;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0) {
                SpawnTriggerGroup(0);
            }
            RemoveSmallEntity(self);
            break;
        case 4:
            /* The US version limits this electric-floor switch to the first five story sections. */
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0
#if !MML2_REGION_JP
                && g_gameplayState.storyProgress < 5
#endif
            ) {
                SpawnTriggerGroup(7);
                ClearGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = 1;
                    unit->type = 2;
                    unit->spawnFlags |= 2;
                    unit->variant = 0;
                    unit->spawn.settings.spawnSetting = 4;
                }
            } else {
                SpawnTriggerGroup(6);
                SetGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
            }
            RemoveSmallEntity(self);
            break;
        case 5:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0) {
                SpawnTriggerGroup(1);
            } else {
                SpawnTriggerGroup(9);
            }
            RemoveSmallEntity(self);
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800FEADC */
void MandaRuinsBSpawner_Variant1(SmallEntity *self)
{
    uint32_t count;
    FrongelPairSpawn *table;
    Actor *frongel;
    uint32_t index;
    uint8_t *spawned = self->data.bytes;
    if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) == 0) {
        count = 2;
        table = g_mandaRuinsBFrongelPairs;
    } else {
        count = 3;
        table = g_mandaRuinsBFrongelPairsLater;
    }
    while (count-- > 0) {
        index = spawned[count];
        if (index != 0) {
            frongel = &g_actors[index - ACTOR_FIRST_INDEX];
            if ((frongel->flags & ENTITY_ACTIVE) != 0 && frongel->type == 0x31) {
                TrackCountingSpawn(&g_actors[(signed char)frongel->spawn.settings.spawnSetting4],
                                   table[count].secondFlag);
            }
        }
    }
    RemoveSmallEntity(self);
}

/* 0x800FEC08 */
int MandaRuinsBSpawner_SpawnFrongelPair(FrongelPairSpawn *pair)
{
    SpawnSpot spot;
    int flags = pair->spawnFlags;
    int secondFlagSet = IsStageFlagSet(pair->secondFlag);
    int firstFlagSet = IsStageFlagSet(pair->firstFlag);
    if ((secondFlagSet | firstFlagSet) == 0) {
        return SpawnCountedFrongel(&pair->x, flags | 0x61, pair->setting, pair->secondFlag)[2];
    }
    spot = *(SpawnSpot *)pair;
    spot.x += pair->offsetX;
    spot.z += pair->offsetZ;
    if (firstFlagSet == 0) {
        SpawnCountedFrongel(&spot.x, flags | 1, pair->setting, pair->firstFlag);
    }
    if (secondFlagSet == 0) {
        SpawnCountedFrongel(&spot.x, flags | 1, pair->setting, pair->secondFlag);
    }
    return 0;
}

/* 0x800E7928 */
void UpdateMandaRuinsB_Area1_Story4(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            flagSet = IsGameFlagSet(FLAG_MANDA_RUINS_B_SCENE_09_SEEN);
            switch (flagSet) {
                default:
                    state->step = 2;
                    break;
                case 0:
                    ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                    SetGameFlag(FLAG_MANDA_RUINS_B_SCENE_09_SEEN);
                    SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                    StartEventScene(EVENT_SCENE_MANDA_RUINS_09);
                    state->step = 1;
                    return;
            }
            break;
        case 1:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_B_BOLA_DEFEATED)) {
                StartEventScene(EVENT_SCENE_MANDA_RUINS_0A);
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 2;
                return;
            }
            break;
    }
    flagSet = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (flagSet == 0) {
        return;
    }
    StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7CC8 */
void UpdateMandaRuinsB_Area1_Story5To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79F8 */
void UpdateMandaRuinsB_Area2(StageEventState *state)
{
    int index;
    if (IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA2_BLOCK_DESTROYED) == 0) {
        index = g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX);
        if ((short)GetMapPieceLife(g_mapCells[index].attribute) < 0) {
            SetGameFlag(FLAG_MANDA_RUINS_B_AREA2_BLOCK_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7B2C */
void UpdateMandaRuinsB_Area6(StageEventState *state)
{
    int index;
    if (IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA6_BLOCK_DESTROYED) == 0) {
        index = g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX);
        if ((short)GetMapPieceLife(g_mapCells[index].attribute) < 0) {
            SetGameFlag(FLAG_MANDA_RUINS_B_AREA6_BLOCK_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7C90 */
void UpdateMandaRuinsB_Area0(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7AFC */
void MandaRuinsB_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7BD0 */
void MandaRuinsB_CheckEventSceneRequest9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C00 */
void MandaRuinsB_CheckEventSceneRequest10(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C30 */
void MandaRuinsB_CheckEventSceneRequest11(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C60 */
void MandaRuinsB_CheckEventSceneRequest12(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7DCC */
void MandaRuinsB_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7DFC */
void MandaRuinsB_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7E2C */
void MandaRuinsB_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F00 */
void MandaRuinsB_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F30 */
void MandaRuinsB_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F60 */
void MandaRuinsB_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F90 */
void MandaRuinsB_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
