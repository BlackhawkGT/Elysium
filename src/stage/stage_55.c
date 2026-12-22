#include "angles.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_map.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_pool_allocation_views.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_runtime_state.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "libapi.h"
#include "license_exam.h"
#include "main_draw_commands.h"
#include "main_resource_bits.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_55.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E72C0 */
void UpdateStage55(void)
{
    g_stage55AreaUpdates[g_currentArea](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(FLAG_DIGGER_TEST_RESULT_SHOWN) && g_eventSceneFlags == 0 && g_dialogueEvent.active == 0) {
        if (!IsGameFlagSet(FLAG_DIGGER_TEST_PASSED) && !IsGameFlagSet(FLAG_DIGGER_TEST_TIME_UP_SHOWN)) {
            return;
        }
        RestorePlayerTransientState();
        if (IsGameFlagSet(FLAG_DIGGER_TEST_FROM_RUMINOA)) {
            BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_STAGE_55_RETURN_TO_RUMINOA_B);
        } else {
            BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_STAGE_55_RETURN_TO_YOSYONKE_GALLERY);
        }
        SetGameFlag(FLAG_DIGGER_TEST_RESULT_SHOWN);
    }
}

/* 0x800E7CCC */
uint32_t ShowStage55TimeUpMessage(void)
{
    if (!IsGameFlagSet(FLAG_DIGGER_TEST_TIME_UP_SHOWN)) {
        if (!IsGameFlagSet(FLAG_DIGGER_TEST_TIME_UP) || g_eventSceneFlags != 0 || g_dialogueEvent.active != 0 ||
            g_playerLife < 0) {
            goto fail;
        }
        BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_STAGE_55_TIME_UP);
        SetGameFlag(FLAG_DIGGER_TEST_TIME_UP_SHOWN);
    }
    return 1;
fail:
    return 0;
}

/* 0x800E7618 */
void ClearStage55Flags(void)
{
    int i;
    int remaining;
    SetGameFlag(FLAG_DOOR_LOCKED(1));
    SetGameFlag(FLAG_DOOR_LOCKED(2));
    i = 15;
    do {
        ClearStageFlag(i + 1);
        remaining = i;
        i--;
    } while (remaining != 0);
}

/* 0x800E73B0 */
void UpdateStage55Area0(StageEventState *state)
{
    GameplayRuntimeState *gameplay;
    switch (state->step) {
        case 1:
            break;
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            ClearGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            if (!IsGameFlagSet(FLAG_DIGGER_TEST_BEGUN)) {
                ClearGameFlag(FLAG_DIGGER_TEST_PASSED);
                ClearGameFlag(FLAG_DIGGER_TEST_TIME_UP);
                ClearGameFlag(FLAG_DIGGER_TEST_RESULT_SHOWN);
                gameplay = &g_gameplayMemory;
                if (gameplay->save.current.difficulty <= 1) {
                    gameplay->stage.examTimeLeft = 5400;
                    BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_STAGE_55_TEST_START_3_MINUTES);
                } else {
                    gameplay->stage.examTimeLeft = 9000;
                    BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_STAGE_55_TEST_START_5_MINUTES);
                }
                state->step++;
                return;
            }
            state->step = 2;
            break;
        case 2:
            if (g_eventSceneFlags == 0) {
                BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_STAGE_55_TEST_PASSED);
                SetGameFlag(FLAG_DIGGER_TEST_PASSED);
                state->step++;
                return;
            }
            break;
    }
}

/* 0x800E7060 */
void SetupStage55(void)
{
    g_actorTypes = g_stage55ActorTypes;
    g_modelTypes = g_stage55ModelTypes;
    g_objectTypes = g_stage55ObjectTypes;
    g_unitTypes = g_stage55UnitTypes;
    g_smallTypes = g_stage55SmallTypes;
    g_stageSpawnTriggers = g_stage55SpawnTriggers;
    g_stageSpawnGroups = g_stage55SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_stage55AreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x14);
    g_stageEventScenes = g_stage55EventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_TUTORIAL, 1);
    g_stageMapDrawer = DrawMapCommon;
    g_minimapDrawer = DrawMinimapGuildAndTutorialRuins;
}

/* 0x800E7C8C */
void TickStage55Timer(void)
{
    GameplayRuntimeState *gameplay = &g_gameplayMemory;
    if (gameplay->stage.examTimeLeft && --gameplay->stage.examTimeLeft == 0)
        SetGameFlag(FLAG_DIGGER_TEST_TIME_UP);
}

/* 0x800E7BD0 */
int CountLiveSmallAmistal(void)
{
    int count;
    uint32_t aliveModels;
    Model *model;
    count = 0;
    aliveModels = g_modelLiveMask;
    model = MODEL_POOL_ENTRIES;
    if (aliveModels != 0) {
        do {
            if ((int32_t)aliveModels < 0 && model->type == 0x2b && (model->spawnFlags & SPAWN_STAGE_TYPE) != 0) {
                count++;
            }
            aliveModels = aliveModels << 1;
            model++;
        } while (aliveModels != 0);
    }
    aliveModels = g_modelLiveMaskHigh;
    model = MODEL_POOL_ENTRIES + 32;
    if (aliveModels != 0) {
        do {
            if ((int32_t)aliveModels < 0 && model->type == 0x2b && (model->spawnFlags & SPAWN_STAGE_TYPE) != 0) {
                count++;
            }
            aliveModels = aliveModels << 1;
            model++;
        } while (aliveModels != 0);
    }
    return count;
}

extern MapTileTextures g_stage55MapTileTextures;
extern uint8_t g_stage55FogLevels[];
extern MapRenderSettings g_stage55AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage55BackgroundLayers[];
extern uint32_t *g_stage55Backdrops[];
extern EntitySpawn *g_stage55AreaEntities[];
extern AreaCamera g_stage55AreaCameras[];
extern AreaDoor *g_stage55AreaDoors[];

/* 0x800E7160 */
void EnterStage55Area(int mode)
{
    LoadMapRenderHeader(&g_stage55MapTileTextures, g_stage55FogLevels,
                        &g_stage55AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage55BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage55Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage55AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage55AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage55AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E74EC */
void UpdateStage55Area1(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                SetGameFlag(FLAG_DIGGER_TEST_BEGUN);
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(0);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(7);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0 && IsStageFlagSet(STAGE_FLAG_STAGE55_AREA1_MIRUMIJEE_DEFEATED)) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7ADC */
void UpdateStage55Area6(StageEventState *state)
{
    if (ShowStage55TimeUpMessage()) {
        return;
    }
    switch (state->step) {
        case 0:
            ClearStage55Flags();
            if (g_difficulty <= 1) {
                SpawnCountingGroup(6);
            } else {
                SpawnCountingGroup(12);
            }
            state->step++;
        case 1:
            if (GetCountingGroupAlive() != 0) {
                break;
            }
            state->step++;
        case 2:
            if (g_dialogueEvent.active == 0) {
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step++;
            }
            break;
    }
    TickStage55Timer();
}

/* 0x800E765C */
void UpdateStage55Area2(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(2);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(8);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7780 */
void UpdateStage55Area3(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(3);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(9);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 1) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E7894 */
void UpdateStage55Area4(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(4);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(10);
                    state->step = 2;
                }
            case 1:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800E79B8 */
void UpdateStage55Area5(StageEventState *state)
{
    if (!ShowStage55TimeUpMessage()) {
        switch (state->step) {
            case 0:
                ClearStage55Flags();
                if (g_difficulty <= 1) {
                    SpawnCountingGroup(5);
                    state->step = 1;
                } else {
                    SpawnCountingGroup(11);
                    state->step = 2;
                }
                break;
            case 1:
                if (GetCountingGroupAlive() == 0 && CountLiveSmallAmistal() == 0) {
                    state->step = 3;
                }
                break;
            case 2:
                if (GetCountingGroupAlive() == 0) {
                    state->step = 3;
                }
                break;
            case 3:
                if (g_dialogueEvent.active == 0) {
                    ClearGameFlag(FLAG_DOOR_LOCKED(2));
                    state->step++;
                }
        }
        TickStage55Timer();
    }
}

/* 0x800F5208 */
void DrawLicenseExamTimer(SmallEntity *self)
{
    DrawLicenseExamTime();
}

/* 0x800F5228 */
void DrawLicenseExamTime(void)
{
    uint32_t color = 0x808080;
    uint32_t *packet;
    uint16_t *spot;
    uint16_t *column;
    uint32_t count;
    uint32_t divisor;
    uint32_t x;
    uint32_t y;
    uint32_t frames;
    uint32_t totalSeconds;
    uint32_t hundredths;
    uint32_t minutes;
    uint32_t seconds;

    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        if (((uint32_t)g_stageSharedValues.examTimeLeft + 1) % 15 != 0 || g_gameplayState.location.bytes.area == 0) {
            spot = g_timerFrameTextureSpots;
            count = 2;
            do {
                packet[0] = 0x9000000;
                packet[1] = color | 0x2c000000;
                packet[2] = (spot[1] << 16) | spot[0];
                packet[3] = (spot[5] << 8) | 0x3c380000 | spot[4];
                packet[4] = (spot[1] << 16) | spot[2];
                packet[5] = (spot[5] << 8) | 0xe0000 | spot[6];
                packet[6] = (spot[3] << 16) | spot[0];
                packet[7] = (spot[7] << 8) | spot[4];
                packet[8] = (spot[3] << 16) | spot[2];
                packet[9] = (spot[7] << 8) | spot[6];
                addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
                packet += 10;
                spot += 8;
            } while (count-- > 0);
        }
        frames = g_stageSharedValues.examTimeLeft;
        totalSeconds = frames / 30;
        hundredths = (frames % 30) * 100 / 30;
        minutes = totalSeconds / 60;
        seconds = totalSeconds % 60;
        column = g_timerDigitColumns;
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (minutes / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            minutes %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (seconds / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            seconds %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (hundredths / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            hundredths %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        g_nextPacket = packet;
    }
}

extern SmallEntityFunc g_licenseExamTimerStates[];

/* 0x800F5198 */
void UpdateLicenseExamTimer(SmallEntity *self)
{
    g_licenseExamTimerStates[self->state](self);
}
