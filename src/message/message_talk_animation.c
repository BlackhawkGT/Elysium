#include "dialogue_event.h"
#include "message_flags.h"
#include "message_window.h"
#include "scalar_types.h"

/* 0x8004BE10 */
void ApplyMessageTalkAnimation(MessageWindow *window)
{
    uint8_t animation = window->talkAnimation & 0x3F;
    uint8_t mode = window->talkAnimation & (MESSAGE_TALK_PLAYER | MESSAGE_TALK_NPC);
    DialogueEvent *dialogue = &g_dialogueEvent;
    if (animation == 0x3F)
        animation = 0xFF;
    switch (mode) {
        case 0:
            break;
        case MESSAGE_TALK_PLAYER:
            window->playerTalkAnimation = animation;
            if (dialogue->active)
                dialogue->playerAnimation = animation;
            break;
        case MESSAGE_TALK_NPC:
            window->npcTalkAnimation = animation;
            if (dialogue->active)
                dialogue->npcAnimation = animation;
            break;
    }
}
