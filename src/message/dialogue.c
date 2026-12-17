#include "dialogue_states.h"
#include "scene_event_control.h"
#include "camera.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_dialogue_position.h"
#include "message_flags.h"
#include "message_functions.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"
#include "flag_names.h"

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
