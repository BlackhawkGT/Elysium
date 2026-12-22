#include "angles.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "camera.h"
#include "colors.h"
#include "controller.h"
#include "defense_platform_glow.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "frame_counter.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_runtime_state.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "nino_roof_spawners.h"
#include "nino_roof_tables.h"
#include "nino_stage_loading.h"
#include "nino_stage_updates.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "quiz.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* clang-format off */
/* 0x800FF848 */
EntitySpawn g_ninoRoofHangarEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x5E, 1, 3, 0, { 0, 0, 0, 0 }   , -128, -1,   0, 3072 }, /* parabola gun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 6, 0, { 0, 128, 0, MESSAGE_NINO_ROOF_HANGAR_WORKER_TALK }, -640, -1, 512, 3072 }, /* Townsperson (Nino Island) */
};
/* clang-format on */

/* clang-format off */
/* 0x800FF870 */
EntitySpawn g_ninoRoofFloorGrate[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x2D, 1, 0, 0, { 0, 0, 0, 0 }, 0, -2656, 0, 0 },
};
/* clang-format on */

extern SmallEntityFunc g_ninoRoofSpawnerVariants[];

extern SmallEntityFunc g_ninoRoofSpawnerStates[];

/* 0x800F9A30 */
void NinoRoofSpawner_Variant1(SmallEntity *self)
{
    if (self->step == 0 && --SMALL_SPAWNER_DATA(self)->extra.timer == 0) {
        SetGameFlag(FLAG_NINO_ROOF_BATTLE_WON);
        self->step = 1;
    }
}

/* 0x800E7A8C */
void UpdateNinoRoof_Hangar_Story9To10(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        if (!IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)) {
            SpawnStageEntities(g_ninoRoofHangarEntities, 2);
            STAGE_EVENT_SET_STEP(state, 1);
            return;
        }
        if (!IsGameFlagSet(FLAG_NINO_ROOF_HANGAR_SCENE_SEEN) && g_dialogueEvent.active == 0) {
            SetGameFlag(FLAG_NINO_ROOF_HANGAR_SCENE_SEEN);
            StartEventScene(EVENT_SCENE_NINO_3A);
        }
        STAGE_EVENT_SET_STEP(state, 1);
    }
}

/* 0x800E767C */
void UpdateNinoRoofArea0_Story6(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetNinoRoofCenterPieces(0);
            if (IsGameFlagSet(FLAG_NINO_ROOF_BATTLE_WON)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 4;
                return;
            }
            if (!IsGameFlagSet(FLAG_NINO_BATTLE_OVER) && IsGameFlagSet(FLAG_NINO_SHIP_DOCK_BATTLE_WON)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnStageEntities(g_ninoRoofArea0Entities, 3);
                PlaySoundAlways(MUSIC_NINO_ROOF_MISSION);
                PlayMissionStart(state, MESSAGE_NINO_ROOF_MISSION);
                STAGE_EVENT_DATA(state)->pairs.stepAndSubStep = 2;
                return;
            }
            SpawnStageEntities(g_ninoRoofFloorGrate, 1);
            state->step = 1;
            return;
        case 1:
            break;
        case 2:
            if (PlayMissionStart(state, MESSAGE_NINO_ROOF_MISSION)) {
                state->step = 3;
                return;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_NINO_ROOF_BATTLE_WON) && !g_dialogueEvent.active) {
                StartEventScene(EVENT_SCENE_NINO_37);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                STAGE_EVENT_DATA(state)->pairs.stepAndSubStep = 4;
                return;
            }
            if (IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED)) {
                BeginDialogueAtPosition(0, 0, 11, 0, MESSAGE_NINO_ROOF_WARP_TO_STAGE_46);
                state->step = 1;
                return;
            }
            break;
        case 4:
            if (IsGameFlagSet(FLAG_NINO_BATTLE_OVER) && !g_dialogueEvent.active) {
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_NINO_38);
                state->step = 5;
            }
            break;
    }
}

/* 0x800E75D8 */
void PrepareNinoIslandArea(void)
{
    SetAreaAutoNav(4, g_ninoIslandAutoNavAreas, g_ninoIslandAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
}

/* 0x800E7250 */
void SetupNinoRoof(void)
{
    unsigned i;
    g_actorTypes = g_ninoRoofActorTypes;
    g_modelTypes = g_ninoRoofModelTypes;
    g_objectTypes = g_ninoRoofObjectTypes;
    g_unitTypes = g_ninoRoofUnitTypes;
    g_smallTypes = g_ninoRoofSmallTypes;
    g_stageSpawnTriggers = g_ninoRoofSpawnTriggers;
    g_stageSpawnGroups = g_ninoRoofSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_ninoRoofEventScenes;
    g_stageVoiceClips = g_ninoRoofVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRoofVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    if (g_gameplayState.storyProgress < 9u || !IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)) {
        if (g_gameplayState.storyProgress == 6) {
            if (!IsGameFlagSet(FLAG_NINO_BATTLE_STARTED))
                SetupStageAudio(MUSIC_NINO_ISLAND, 0);
        } else if (!IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))
            SetupStageAudio(MUSIC_NINO_ISLAND, 0);
    }
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapNinoIsland;
}

void SetupNinoRoof_Stage1802(void)
{
    unsigned i;
    g_actorTypes = g_stage1802NinoRoofActorTypes;
    g_modelTypes = g_ninoRoofModelTypes;
    g_objectTypes = g_ninoRoofObjectTypes;
    g_unitTypes = g_ninoRoofUnitTypes;
    g_smallTypes = g_ninoRoofSmallTypes;
    g_stageSpawnTriggers = g_ninoRoofSpawnTriggers;
    g_stageSpawnGroups = g_ninoRoofSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_ninoRoofEventScenes;
    g_stageVoiceClips = g_ninoRoofVoiceClips;
    g_stageVoiceClipsHigh = g_ninoRoofVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    if (g_gameplayState.storyProgress < 9u || !IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)) {
        if (g_gameplayState.storyProgress == 6) {
            if (!IsGameFlagSet(FLAG_NINO_BATTLE_STARTED))
                SetupStageAudio(MUSIC_NINO_ISLAND, 0);
        } else if (!IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))
            SetupStageAudio(MUSIC_NINO_ISLAND, 0);
    }
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800E7418 */
void EnterNinoRoofArea(int mode)
{
    LoadMapRenderHeader(&g_ninoRoofMapTileTextures, g_ninoRoofAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_ninoRoofAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoRoofBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoRoofBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoRoofAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoRoofAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_ninoRoofAreaDoors[g_gameplayState.location.bytes.area];
    switch (g_gameplayState.location.bytes.area) {
        case 0:
            if (g_storyProgress == 6 && IsGameFlagSet(FLAG_NINO_SHIP_DOCK_BATTLE_WON))
                SelectSpecialWeaponMode(1);
            else
                SelectSpecialWeaponMode(0);
            g_minimapDrawer = DrawMinimapNinoIsland;
            break;
        case 1:
            SelectSpecialWeaponMode(1);
            g_minimapDrawer = DrawMinimapNinoIsland;
            break;
        case 2:
            SelectSpecialWeaponMode(0);
            g_minimapDrawer = DrawMinimapNinoIsland;
            break;
        case 3:
        case 4:
        case 5:
            SelectSpecialWeaponMode(0);
            g_minimapDrawer = 0;
            break;
    }
}

/* 0x800E7834 */
void UpdateNinoRoof_Hangar_Story6To8(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SpawnStageEntities(g_ninoRoofHangarEntities, 2);
        STAGE_EVENT_SET_STEP(state, 1);
    }
}

/* 0x800E7884 */
void UpdateNinoRoofArea0_Story7To8(StageEventState *state)
{
    if (state->step == 0) {
        SetNinoRoofCenterPieces(0);
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SpawnStageEntities(g_ninoRoofFloorGrate, 1);
        state->step = 1;
    }
}

/* 0x800E78DC */
void UpdateNinoRoofArea0_Story9To10(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetNinoRoofCenterPieces(0);
        SpawnStageEntities(g_ninoRoofFloorGrate, 1);
        state->step = 1;
    }
}

/* 0x800E7C3C */
void SetNinoRoofCenterPieces(int pieceState)
{
    MapCell **cells = &g_mapCells;
    unsigned cellIndex;
    cellIndex = g_mapCellCountX * (64u - g_mapCellMinZ) + 64;
    cellIndex -= g_mapCellMinX;
    SetMapPieceState((*cells)[cellIndex].attribute, pieceState);
    cellIndex = g_mapCellCountX * (64u - g_mapCellMinZ) + 63;
    cellIndex -= g_mapCellMinX;
    SetMapPieceState((*cells)[cellIndex].attribute, pieceState);
    cellIndex = g_mapCellCountX * (63u - g_mapCellMinZ) + 64;
    cellIndex -= g_mapCellMinX;
    SetMapPieceState((*cells)[cellIndex].attribute, pieceState);
    cellIndex = g_mapCellCountX * (63u - g_mapCellMinZ) + 63;
    cellIndex -= g_mapCellMinX;
    SetMapPieceState((*cells)[cellIndex].attribute, pieceState);
}

/* 0x800F9938 */
uint32_t TriggerListedModel(const void *unused, uint8_t *modelList, int index)
{
    Model *model;
    if (!IsStageFlagSet(index + 0x10)) {
        model = &g_models[modelList[index] - MODEL_FIRST_INDEX];
        if ((signed char)model->spawn.settings.spawnSetting == 0) {
            model->spawn.settings.spawnSetting = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x800F99C0 */
int SetListedModelSpawnSetting2(const void *unused, uint8_t *modelList, int index)
{
    Model *model;
    if (!IsStageFlagSet(index + 0x10)) {
        model = &g_models[modelList[index] - MODEL_FIRST_INDEX];
        model->spawn.settings.spawnSetting = 2;
        return 1;
    }
    return 0;
}

/* 0x800F9A84 */
void RespawnGlydeDracheAtRotatingSpots(SmallEntity *spawner)
{
    unsigned int i;
    GlydeDracheRotatingSpawnerData *data = GLYDE_DRACHE_ROTATING_SPAWNER_DATA(spawner);
    uint32_t flagSet;
    int clearedFlagCount;
    EntityPosition point;
    Model *model;
    GlydeDracheSpawnSpot *spot;

    switch (spawner->step) {
        case 0:
            if (IsStageFlagSet(STAGE_FLAG_NINO_ROOF_ROTATING_SPOT_DRACHE_GONE)) {
                data->timer = 30;
                spawner->step = 1;
                return;
            }
            clearedFlagCount = 0;
            i = 7;
            do {
                flagSet = IsStageFlagSet(i + 0x18);
                clearedFlagCount += flagSet ^ 1;
            } while (i-- > 0);
            model = &g_models[data->modelIndex - MODEL_FIRST_INDEX];
            model->spawn.settings.spawnSetting2 = clearedFlagCount;
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                spawner->step = 2;
                return;
            }
            break;
        case 2:
            spot = &g_glydeDracheRotatingSpots[data->spotIndex];
            point.x.value = spot->x << 16;
            point.y.value = spot->y << 16;
            point.z.value = spot->z << 16;
            if (IsOffScreenAndFar(&point, 0)) {
                ClearStageFlag(STAGE_FLAG_NINO_ROOF_ROTATING_SPOT_DRACHE_GONE);
                SpawnCountedGlydeDracheAtPoint(0, 0, (struct SpawnSpot *)spot,
                                               STAGE_FLAG_NINO_ROOF_ROTATING_SPOT_DRACHE_GONE);
                spawner->step = 0;
            }
            data->spotIndex = data->spotIndex + 1U & 3;
            break;
    }
}

/* 0x800F9CC4 */
void CountUpSixDigitCounter(SmallEntity *counter)
{
    NinoRoofCounterData *data = (NinoRoofCounterData *)&counter->data;
    EntityHeader *counterOwner;
    int remaining;
    uint32_t color;
    uint32_t *packet;
    uint16_t *quad;
    uint16_t *digitX;
    uint32_t count;
    int divisor;
    uint32_t x;
    uint32_t y;

    counterOwner = data->owner;
    divisor = 100000;
    data->value += g_ninoRoofCounterSteps[(signed char)counterOwner->spawn.settings.spawnSetting2];
    if (data->value > 999999) {
        data->value = 999999;
        SetGameFlag(FLAG_NINO_ROOF_COUNTER_FULL);
    }
    color = COLOR_NEUTRAL;
    switch ((signed char)counterOwner->spawn.settings.spawnSetting2) {
        case 1:
            if ((g_frameCounter & 0x10) != 0) {
                color = 0x2020f0;
            }
            break;
        case 2:
            if ((g_frameCounter & 4) != 0) {
                color = 0x2020f0;
            }
            break;
    }
    BeginScreenSide(&g_currentDrawBuffer->orderingTable[2], 2); /* widescreen */
    if (!DrawRepairCounterUI(data->value, color)) { /* native UI */
    packet = g_nextPacket;
    quad = g_ninoRoofCounterLabelQuads[0];
    count = 2;
    do {
        packet[0] = 0x9000000;
        packet[1] = color | 0x2c000000;
        packet[2] = (quad[1] << 16) | quad[0];
        packet[3] = (quad[5] << 8) | 0x3c380000 | quad[4];
        packet[4] = (quad[1] << 16) | quad[2];
        packet[5] = (quad[5] << 8) | 0xe0000 | quad[6];
        packet[6] = (quad[3] << 16) | quad[0];
        packet[7] = (quad[7] << 8) | quad[4];
        packet[8] = (quad[3] << 16) | quad[2];
        packet[9] = (quad[7] << 8) | quad[6];
        addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
        packet += 10;
        quad += 8;
    } while (count-- > 0);
    digitX = g_ninoRoofCounterDigitXs;
    remaining = data->value;
    count = 3;
    do {
        x = *digitX++;
        y = (remaining / divisor) * 8;
        packet[0] = 0x9000000;
        packet[1] = color | 0x2c000000;
        packet[2] = x | 0x220000;
        packet[3] = y | 0x3c388000;
        packet[4] = (x + 8) | 0x220000;
        packet[5] = (y + 8) | 0xe8000;
        packet[6] = x | 0x320000;
        packet[7] = y | 0x9000;
        packet[8] = (x + 8) | 0x320000;
        packet[9] = (y + 8) | 0x9000;
        addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
        packet += 10;
        remaining %= divisor;
        divisor /= 10;
    } while (count-- > 0);
    g_nextPacket = packet;
    } /* end of native UI */
    EndScreenSide(); /* widescreen */
}

/* 0x800F94DC */
void SetupNinoRoofSpawns(SmallEntity *spawner)
{
    Actor *entity;
    Model *model;
    SpawnSpot *spot;
    unsigned i;
    int countingGroup;

    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    switch (spawner->variant) {
        case 0: {
            SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
            g_gameplayMemory.stage.ninoRoof.birdbotSpots = 0;
            g_gameplayMemory.stage.ninoRoof.birdbotsDropped = 0;
            g_gameplayMemory.stage.ninoRoof.unusedSetupWord = 0;
            spot = g_ninoRoofActorSpots;
            i = 3;
            do {
                countingGroup = i + 1;
                entity = CreateActor();
                if (entity != 0) {
                    entity->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    entity->type = 0x2d;
                    entity->subtype = 1;
                    entity->variant = 1;
                    entity->spawn.settings.spawnSetting4 = countingGroup;
                    entity->spawnFlags |= 2;
                    entity->position.components.x.value = spot->x << 16;
                    entity->position.components.y.value = spot->y << 16;
                    entity->position.components.z.value = spot->z << 16;
                    entity->rotation.heading = spot->a;
                    TrackCountingSpawn(entity, countingGroup);
                }
                spot++;
            } while (i-- > 0);
            data->timer2Data.signals.signal = 4;
            spot = g_ninoRoofGlydeDracheSpots;
            i = 1;
            do {
                countingGroup = i + 0x10;
                model =
                    (Model *)SpawnCountedGlydeDracheAtPoint(g_ninoRoofGlydeDracheVariants[i], 0, spot, countingGroup);
                if (model != 0) {
                    data->extra.actorIndices[i] = model->index;
                }
                spot++;
            } while (i-- > 0);
            break;
        }
        case 1:
            SMALL_SPAWNER_DATA(spawner)->extra.timer = 2400;
            break;
        case 2: {
            GlydeDracheRotatingSpawnerData *data = GLYDE_DRACHE_ROTATING_SPAWNER_DATA(spawner);
            spot = (SpawnSpot *)&g_glydeDracheRotatingSpots[2];
            model = (Model *)SpawnCountedGlydeDracheAtPoint(0, 0, spot, STAGE_FLAG_NINO_ROOF_ROTATING_SPOT_DRACHE_GONE);
            if (model != 0) {
                data->modelIndex = model->index;
            }
            break;
        }
        case 3:
            SMALL_SPAWNER_DATA(spawner)->extra.actor =
                &g_actors[(signed char)spawner->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

/* 0x800F9744 */
void RespawnGlydeDracheFromStageFlags(SmallEntity *spawner)
{
    SmallSpawnerData *data;
    uint32_t flagSet;
    Model *model;
    unsigned i;
    uint32_t stageFlag;
    SpawnSpot *spot;
    int missingCount;
    data = SMALL_SPAWNER_DATA(spawner);
    missingCount = 0;
    /* Holds the birdbot flag bits first, then a stage flag number. */
    stageFlag = 0;
    for (i = (signed char)data->timer2Data.signals.signal; i-- > 0;) {
        flagSet = IsStageFlagSet(i + 1);
        stageFlag |= flagSet << i;
        missingCount += flagSet ^ 1;
    }
    g_gameplayMemory.stage.ninoRoof.birdbotSpots = stageFlag;
    switch (g_gameplayMemory.stage.ninoRoof.birdbotsDropped) {
        case 1:
            if (data->timer2Data.group.groupStatus == 0) {
                SetStageFlag(STAGE_FLAG_NINO_ROOF_BIRDBOT_SLOT_5_FREE);
                SetStageFlag(STAGE_FLAG_NINO_ROOF_BIRDBOT_SLOT_6_FREE);
                data->timer2Data.signals.signal = 6;
                data->timer2Data.group.groupStatus = 1;
            }
    }
    if ((signed char)data->timer2Data.signals.waitTimer == 0) {
        if (missingCount < (signed char)data->timer2Data.signals.signal) {
            TriggerListedModel(spawner, (unsigned char *)data, 0);
        }
        NEXT_RANDOM2();
        spot = &NINO_ROOF_SPAWN_SPOTS->spots[g_randomSeed & 3];
        for (i = 2; i-- > 0;) {
            stageFlag = i + 0x10;
            if (IsStageFlagSet(stageFlag)) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    model->type = 0x1b;
                    model->subtype = 0;
                    model->variant = 1;
                    model->spawn.settings.spawnSetting = 0;
                    if (i == 0) {
                        model->variant = 2;
                        model->spawn.settings.spawnSetting = 1;
                    }
                    model->position.components.x.value = spot->x * 65536;
                    model->position.components.y.value = spot->y * 65536;
                    model->position.components.z.value = spot->z * 65536;
                    ClearStageFlag(stageFlag);
                    TrackCountingSpawn(model, stageFlag);
                    ++spot;
                    data->extra.actorIndices[i] = model->index;
                }
            }
        }
    }
}

/* 0x800F9708 */
void NinoRoofSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_ninoRoofSpawnerVariants, variant)(self);
}

/* 0x800F94A0 */
void UpdateNinoRoofSpawner(SmallEntity *self)
{
    g_ninoRoofSpawnerStates[self->state](self);
}

/* 0x800E7934 */
void UpdateNinoRoofArea1(StageEventState *state)
{
    if (g_eventSceneFlags != 0) {
        return;
    }
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            if (IsGameFlagSet(FLAG_NINO_ROOF_HANGAR_SCENE_SEEN)) {
                SetNinoRoofCenterPieces(2);
                SpawnStageEntities(g_ninoRoofArea1Entities, 2);
                PlaySoundAlways(MUSIC_PARABOLA_GUN_MISSION);
                PlayMissionStart(state, MESSAGE_NINO_ROOF_PARABOLA_GUN_MISSION);
                STAGE_EVENT_DATA(state)->pairs.stepAndSubStep = 1;
                return;
            }
            state->step = 3;
            break;
        case 1:
            if (!PlayMissionStart(state, MESSAGE_NINO_ROOF_PARABOLA_GUN_MISSION)) {
                return;
            }
            state->step = 2;
            break;
        case 2:
            if (IsGameFlagSet(FLAG_NINO_ROOF_COUNTER_FULL) && g_dialogueEvent.active == 0) {
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_NINO_3B);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                state->step = 3;
                break;
            }
            if (!IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED)) {
                return;
            }
            if (g_playerLife < 0) {
                return;
            }
            BeginDialogueAtPosition(0, 0, 11, 0, MESSAGE_NINO_ROOF_WARP_TO_STAGE_46);
            state->step = 3;
            break;
    }
}

/* 0x800E760C */
void UpdateNinoRoof(void)
{
    StageEventState *state = &g_stageEventState;
    StageAreaUpdate **areaUpdates = g_ninoRoofAreaUpdates;
    areaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](state);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E782C */
void NinoRoof_DoNothing(StageEventState *state)
{
}

/* clang-format off */
/* 0x800FF884 */
EntitySpawn g_ninoRoofArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00            , 0x5E, 0, 0, 0, { 0, 0, 0, 0 }, -128, -3393, 0, 3072 }, /* parabola gun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x38, 0, 0, 0, { 0, 0, 0, 0 }, 9728, -3328, 0,  128 }, /* Glyde's missile launcher */
};
/* clang-format on */
