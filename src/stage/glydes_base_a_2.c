#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "item_ids.h"
#include "items.h"
#include "message_ids.h"
#include "audio_state.h"
#include "flag_names.h"
#include "player_struct.h"
#include "player.h"
#include "stage_event_state.h"
#include "stage_data.h"
#include "stage_functions.h"
#include "message_functions.h"
#include "map_piece.h"
#include "sound_names.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"

/* 0x800E7D20 */
void UpdateGlydesBaseA_Area2(StageEventState *state)
{
    unsigned int index;
    Actor *actor;
    Player *player;
    SmallEntity *smallEntity;
    Model *model;
    uint32_t x;
    uint32_t z;

    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_GLYDES_BASE_PILOTS_DEFEATED) == 0) {
        switch (state->step) {
            case 0:
                if (g_eventScene.flags != 0) {
                    return;
                }
                state->step = -1;
                index = 0x28;
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_3) == 0) {
                    state->step = 1;
                    SetGameFlag(FLAG_DOOR_LOCKED(3));
                    if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_3_DROPPED) != 0) {
                        state->step = 6;
                        SpawnGlydesBaseGateKey(2);
                    } else {
                        SpawnCountingGroup(2);
                        index = 0x27;
                    }
                }
                PlaySoundAlways(index);
                if (state->step != 1) {
                    return;
                }
            case 1:
                if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_3_DROPPED) == 0 &&
                    ShowGlydesBaseMissionIntro(&g_stageEventEntityTable.event, MESSAGE_GLYDES_BASE_A_TANKS_MISSION) !=
                        0) {
                    state->step++;
                }
                break;
            case 2:
                state->step++;
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_3) != 0) {
                    return;
                }
                smallEntity = SpawnGlydesBaseMessageTrigger(0xe, MESSAGE_GLYDES_BASE_A_WAY_INTO_TOWER);
                if (smallEntity != 0) {
                    smallEntity->position.x = 1800; /* ShowMessageAfterDelay waits this many frames */
                }
                g_glydesBaseEnemiesLeft = 3;
                return;
            case 3:
                if (IsGameFlagSet(FLAG_GLYDES_BASE_CARD_KEY_3_DROPPED) != 0) {
                    state->step++;
                    state->subPhase = 60;
                    FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                    return;
                }
                break;
            case 4:
                if (--state->subPhase == 0) {
                    state->step++;
                    g_glydesBaseItemX = -1024;
                    g_glydesBaseItemZ = 0;
                    model = g_models;
                    for (index = 0; index < 64; index++) {
                        if ((model->index & 0x20) != 0 && model->type == 0x42) {
                            g_glydesBaseItemX = model->position.coordinates.x.parts.units;
                            g_glydesBaseItemZ = model->position.coordinates.z.parts.units;
                        }
                        model++;
                    }
                    StartEventScene(EVENT_SCENE_CALBANIA_22);
                    return;
                }
                break;
            case 5:
                state->step++;
                model = SpawnGlydesBaseGateKey(2);
                model->position.coordinates.x.parts.units = g_glydesBaseItemX;
                model->position.coordinates.z.parts.units = g_glydesBaseItemZ;
                PlaySoundAlways(0x28);
                return;
            case 6:
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_3) != 0) {
                    state->step++;
                    ClearGameFlag(FLAG_DOOR_LOCKED(3));
                }
                break;
        }
    } else {
        switch (state->step) {
            case 0:
                state->step++;
                SetMapPieceState(g_mapCells[g_mapCellCountX * (70u - g_mapCellMinZ) + (62u - g_mapCellMinX)].attribute,
                                 3);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (64u - g_mapCellMinZ) + (66u - g_mapCellMinX)].attribute,
                                 3);
            case 1:
                state->step++;
                if (g_glydesBaseScene25Shown == 0) {
                    g_glydesBaseScene25Shown = 1;
                    StartEventScene(EVENT_SCENE_CALBANIA_25);
                }
                break;
            case 2:
                if ((g_playingStreamChannels & 1) == 0) {
                    PlaySoundAlways(0x29);
                }
                state->step++;
                g_glydesBaseCountdown = 3630;
                smallEntity = CreateSmallEntity();
                if (smallEntity != 0) {
                    smallEntity->flags |= ENTITY_ACTIVE;
                    smallEntity->index |= 0xe0;
                    smallEntity->type = 0x22;
                    smallEntity->subtype = 0;
                    smallEntity->spawn.owner = (void *)&g_glydesBaseCountdown;
                }
                SpawnCountingGroup(3);
                actor = CreateActor();
                if (actor != 0) {
                    actor->flags = 3;
                    actor->spawnFlags |= 2;
                    actor->type = 0x71;
                    actor->subtype = 0;
                    actor->variant = 0x81;
                    actor->position.coordinates.x.parts.units = -7;
                    actor->position.coordinates.y.parts.units = 0;
                    actor->position.coordinates.z.parts.units = 2232;
                    actor->rotation.heading = 608;
                    g_glydesBaseShu = actor;
                }
            case 3:
                if (ShowGlydesBaseMissionIntro(&g_stageEventEntityTable.event, MESSAGE_GLYDES_BASE_A_ESCAPE_MISSION) !=
                    0) {
                    state->step++;
                }
                break;
            case 4:
                if (g_playerLife < 0) {
                    break;
                }
                if (--g_glydesBaseCountdown == 0) {
                    state->step = 5;
                    ClearGameFlag(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
                    FadeOutAudioChannels(AUDIO_CHANNELS_ALL, 1023, 0);
                    if (IsCurrentStreamPlaying() != 0) {
                        BeginCurrentStreamFade(16);
                    }
                    ResetAllMessageBoxes(1);
                    BeginDialogueAtPosition(0, 0, 0xb, 1, MESSAGE_GLYDES_BASE_A_WARP_TO_CALBANIA_BASE_FRONT);
                    break;
                }
                if (g_glydesBaseCountdown % 30 == 0 && g_glydesBaseCountdown <= 900) {
                    PlaySound(SOUND_GLYDES_BASE_COUNTDOWN_TICK);
                }
                if (g_glydesBaseCountdown == 480) {
                    SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_A_HURRY_OUT);
                }
                if (g_glydesBaseCountdown == 2700 && g_glydesBaseHintShown == 0) {
                    SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_A_FIND_THE_EXIT);
                }
                actor = g_glydesBaseShu;
                player = &g_player;
                if ((signed char)player->airborne == 0 && actor->airborne == 0) {
                    x = (uint16_t)player->position.coordinates.x.parts.units;
                    z = (uint16_t)player->position.coordinates.z.parts.units;
                    if (x > 0xf600 && x < 0xf640 && z > 352 && z < 608) {
                        x = (uint16_t)actor->position.coordinates.x.parts.units;
                        z = (uint16_t)actor->position.coordinates.z.parts.units;
                        if (x > 0xf600 && x < 0xf640 && z > 352 && z < 608) {
                            state->step++;
                            SetGameFlag(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
                            FadeOutAudioChannels(AUDIO_CHANNELS_ALL, 1023, 0);
                            if (IsCurrentStreamPlaying() != 0) {
                                BeginCurrentStreamFade(16);
                            }
                            ResetAllMessageBoxes(1);
                            BeginDialogueAtPosition(0, 0, 0xb, 1, MESSAGE_GLYDES_BASE_A_WARP_TO_CALBANIA_BASE_FRONT);
                        } else if (g_glydesBaseHintShown == 0) {
                            g_glydesBaseHintShown = 1;
                            SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_A_DONT_LEAVE_HER);
                        }
                    }
                }
                break;
        }
    }
}
