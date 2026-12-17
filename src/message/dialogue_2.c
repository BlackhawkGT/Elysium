#include "message_dialogue_position.h"
#include "game_macros.h"
#include "dialogue_event.h"
#include "player_struct.h"
#include "gameplay_state.h"
#include "game_globals.h"
#include "game_functions.h"
#include "camera.h"
#include "angles.h"
#include "flag_names.h"
#include "world_functions.h"

/* 0x800BE2D4 */
void BeginDialogueEvent(EntityPosition *targetPos, EntityRotation *targetRot, int flags, int window, int messageId)
{
    DialogueEvent *dialogue = &g_dialogueEvent;
    Player *player = &g_player;
    short targetHeading;
    int headingFromPlayer;
    if (g_gameplayState.stateData.bytes.state < 3 || g_gameplayState.stateData.bytes.state > 4) {
        return;
    }
    if (GetMessageBoxStatus((signed char)window) != 0) {
        ResetMessageBox(dialogue->window, 1);
    }
    dialogue->active = 1;
    dialogue->flags = (uint8_t)flags;
    *(short *)&dialogue->state = (short)(flags >> 16);
    *(uint16_t *)&dialogue->window = (uint16_t)window;
    dialogue->messageId = (uint16_t)messageId;
    dialogue->timer = 0;
    /* A target position needs a target rotation too: its heading is read even when it is kept. */
    if (targetPos != 0 && dialogue->state == 0) {
        dialogue->targetPos = targetPos;
        if (flags & DLG_KEEP_TARGET_HEADING)
            dialogue->targetRot = 0;
        else
            dialogue->targetRot = targetRot;
        targetHeading = (uint16_t)(targetRot != 0 ? targetRot->heading : 0) << 4;
        headingFromPlayer = GetHeadingTo(&g_player.position.coordinates, dialogue->targetPos);
        targetHeading >>= 4;
        headingFromPlayer = (short)((uint32_t)headingFromPlayer << 4) >> 4;
        dialogue->savedHeading = targetHeading;
        dialogue->headingToTarget = headingFromPlayer;
        g_cameraState.blendMode = 0;
    } else {
        dialogue->targetPos = 0;
        dialogue->targetRot = 0;
        dialogue->savedHeading = g_cameraState.rotation.angles.yaw & ANGLE_MASK;
        dialogue->headingToTarget = g_cameraState.rotation.angles.yaw & ANGLE_MASK;
    }
    player->controlLock |= PLAYER_CONTROLS_LOCKED;
}

/* 0x800BDB60 */
void TalkToCharacter(DialogueEvent *talk)
{
    Player *player = &g_player;
    Camera *camera = &g_cameraState;
    short turn;
    short closedEarly;
    switch (talk->phase) {
        case 0:
            if (talk->flags & 1) {
                player->talking = 1;
            }
            if (player->action != 0) {
                if ((signed char)player->airborne == 2) {
                    player->airborne = 1;
                }
                break;
            }
            talk->phase++;
        case 1:
            player->action = 0x12;
            player->actionStep = 0;
            if (player->carryFlags == 0) {
                player->interactTarget = 0;
            }
            if (talk->messageId >= 0) {
                OpenMessageBox(talk->window, g_loadedMessages, talk->messageId);
            }
            if (talk->targetPos == 0) {
                talk->phase += 2;
                return;
            }
            SetTalkCameraTarget(talk->targetPos);
            if (talk->targetRot != 0) {
                talk->phase++;
            } else {
                talk->phase += 2;
            }
            return;
        case 2:
            turn = (talk->headingToTarget - talk->targetRot->heading) & ANGLE_MASK;
            if (turn < 0 ? -turn > ANGLE_180 : turn > ANGLE_180) {
                turn -= ANGLE_360;
            }
            if ((turn < 0 ? -turn : turn) > 128) {
                if (turn > 0) {
                    talk->targetRot->heading += 128;
                } else {
                    talk->targetRot->heading -= 128;
                }
                return;
            }
            talk->targetRot->heading = talk->headingToTarget;
            if (camera->blendMode == 0) {
                talk->phase++;
                return;
            }
            break;
        case 3:
            g_waitingMessageBoxes &= ~(1 << *(int16_t *)&talk->window);
            talk->phase++;
        case 4:
            if (player->action == 0xe || player->action == 0xf) {
                ResetMessageBox(talk->window, 1);
                closedEarly = 1;
            } else {
                closedEarly = 0;
            }
            if (GetMessageBoxStatus(talk->window) & 1) {
                return;
            }
            if (talk->targetPos != 0) {
                StartTalkCameraBlend(closedEarly);
                if (talk->targetRot != 0) {
                    talk->phase++;
                } else {
                    talk->phase += 2;
                }
                return;
            }
            talk->phase += 2;
            return;
        case 5:
            turn = (talk->savedHeading - talk->targetRot->heading) & ANGLE_MASK;
            if (turn < 0 ? -turn > ANGLE_180 : turn > ANGLE_180) {
                turn -= ANGLE_360;
            }
            if ((turn < 0 ? -turn : turn) > 128) {
                if (turn > 0) {
                    talk->targetRot->heading += 128;
                } else {
                    talk->targetRot->heading -= 128;
                }
                return;
            }
            talk->targetRot->heading = talk->savedHeading;
            if (camera->blendMode == 0) {
                talk->phase++;
                return;
            }
            break;
        case 6:
            if (GetMessageBoxStatus(talk->window) == 0) {
                if ((talk->flags & DLG_KEEP_PLAYER_LOCKED) == 0) {
                    player->controlLock = 0;
                }
                if (talk->flags & 1) {
                    player->talking = 0;
                }
                talk->active = 0;
            }
            break;
    }
}
