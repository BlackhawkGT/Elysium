#include "area_transition.h"
#include "dialogue_event.h"
#include "scene_data.h"
#include "manda_ruins_stage.h"
#include "stage_loading.h"
#include "gameplay_state.h"
#include "area_camera.h"
#include "background_layers.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "trigger_spawner.h"
#include "angles.h"
#include "callbacks.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "drache_ships.h"
#include "save_state_views.h"
#include "sera.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "manda_ruins_b_steps.h"
#include "stage_data.h"
#include "entity_dispatch.h"
#include "sound_names.h"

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

/* 0x800E78CC */
void ResetStageAreaEvents(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* 0x800E7C90 */
void UpdateMandaRuinsB_Area0(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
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

extern SmallEntityFunc g_mandaRuinsBSpawnerVariant2Steps[];

/* 0x800FEDC8 */
void MandaRuinsBSpawner_Variant2(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsBSpawnerVariant2Steps, step)(self);
}

extern SmallEntityFunc g_mandaRuinsBSpawnerStates[];

/* 0x800FE4B4 */
void UpdateMandaRuinsBSpawner(SmallEntity *self)
{
    g_mandaRuinsBSpawnerStates[self->state](self);
}

extern SmallEntityFunc g_mandaRuinsBSpawnerVariants[];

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
