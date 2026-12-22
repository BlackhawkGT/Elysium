#include "angles.h"
#include "camera.h"
#include "dialogue_event.h"
#include "dialogue_states.h"
#include "draw_env.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_data.h"
#include "message_dialogue_position.h"
#include "message_flags.h"
#include "message_functions.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_event_control.h"
#include "sound_names.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x800BE0FC */
void PauseThenShowDialogueText(DialogueEvent *dialogue)
{
    Player *player = &g_player;
    switch (dialogue->phase) {
        case 0:
            player->action = 0x12;
            player->levelPitch = 1;
            player->actionStep = 0;
            player->interactTarget = 0;
            g_playerInvincibleSigned = 0xff;
            dialogue->timer = 19;
            dialogue->phase++;
            break;
        case 1:
            if (--dialogue->timer == 0) {
                /* State 2 and phase 1 in one store. */
                *(uint16_t *)&dialogue->state = 0x102;
                return;
            }
            break;
    }
}

/* 0x800BDFC0 */
void WaitThenShowDialogueText(DialogueEvent *dialogue)
{
    Player *player = &g_player;
    switch (dialogue->phase) {
        case 0:
            player->interactTarget = 0;
            *(signed char *)&player->invincible = 0xff;
            if (player->action != 0 && player->action != 2) {
                return;
            }
            dialogue->phase++;
        case 1:
            player->action = PLAYER_ACTION_20_IN_DIALOGUE;
            player->actionStep = 0;
            if ((dialogue->flags & DLG_SILENT) == 0) {
                PlaySoundAlways(SOUND_MESSAGE_OPEN);
            }
            if (dialogue->messageId >= 0) {
                OpenMessageBox(dialogue->window, DIALOGUE_TEXT_TABLE, dialogue->messageId);
            }
            dialogue->phase++;
            return;
        case 2:
            if ((GetMessageBoxStatus(dialogue->window) & 1) == 0) {
                dialogue->phase++;
            }
            return;
        case 3:
            if (GetMessageBoxStatus(dialogue->window) == 0 && player->action != PLAYER_ACTION_20_IN_DIALOGUE) {
                dialogue->active = 0;
            }
            return;
    }
}

/* 0x800BE268 */
void BeginDialogueAtPosition(short *position, struct EntityRotation *rotation, uint32_t flags, int window,
                             int messageId)
{
    if (position != 0) {
        g_dialogueTargetPoint.x.value = position[0] * 65536;
        g_dialogueTargetPoint.y.value = position[1] * 65536;
        g_dialogueTargetPoint.z.value = position[2] * 65536;
        BeginDialogueEvent(&g_dialogueTargetPoint, rotation, flags, window, messageId);
        return;
    }
    BeginDialogueEvent(0, 0, flags, window, messageId);
}

/* 0x800BE218 */
void BeginDialogueWithEntity(EntityBody *entity, uint32_t flags, int window, int messageId)
{
    if (entity != 0) {
        BeginDialogueEvent(&entity->position.coordinates, &entity->rotation, flags, window, messageId);
        return;
    }
    BeginDialogueEvent(0, 0, flags, window, messageId);
}

/* 0x800BE184 */
void EndDialogueEvent(void)
{
    DialogueEvent *dialogue = &g_dialogueEvent;
    Player *player = &g_player;
    Camera *camera = &g_cameraState;
    dialogue->active = 0;
    if (dialogue->targetPos != 0) {
        RestoreCameraAfterDialogue(camera);
    }
    if (dialogue->targetRot != 0) {
        dialogue->targetRot->heading = dialogue->savedHeading;
    }
    if ((dialogue->flags & 1) != 0) {
        player->talking = 0;
    }
    if ((dialogue->flags & DLG_KEEP_PLAYER_LOCKED) == 0) {
        player->controlLock = 0;
    }
}

/* 0x800BDB14 */
void UpdateDialogue(void)
{
    DialogueEvent *dialogue = &g_dialogueEvent;
    if (dialogue->active != 0) {
        g_dialogueStates[dialogue->state](dialogue);
    }
}

/* 0x800BDEF4 */
void ShowDialogueText(DialogueEvent *dialogue)
{
    int16_t *messageId;
    Player *player = &g_player;
    switch (dialogue->phase) {
        case 0:
            player->action = PLAYER_ACTION_19_IN_DIALOGUE;
            player->actionStep = 0;
            player->interactTarget = 0;
            g_playerInvincibleSigned = 0xff;
            messageId = &dialogue->messageId;
            if (*messageId >= 0) {
                OpenMessageBox(dialogue->window, DIALOGUE_TEXT_TABLE, *messageId);
            }
            dialogue->phase++;
            break;
        case 1:
            if (player->action != PLAYER_ACTION_19_IN_DIALOGUE) {
                if (dialogue->state == 1) {
                    dialogue->active = 0;
                    return;
                }
                /* State 2 and phase 0 in one store. */
                *(uint16_t *)&dialogue->state = 2;
                player->controlLock = PLAYER_CONTROLS_LOCKED;
                g_playerInvincibleSigned = 0xff;
                return;
            }
            break;
    }
}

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
