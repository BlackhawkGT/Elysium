#ifndef MML2_DIALOGUE_EVENT_H
#define MML2_DIALOGUE_EVENT_H

#include "scalar_types.h"

typedef struct DialogueEvent {
    signed char active;
    uint8_t flags;
    signed char state;
    signed char phase;
    signed char window;
    uint8_t _05;
    int16_t messageId;
    int16_t timer;
    uint8_t playerAnimation;
    uint8_t npcAnimation;
    struct EntityPosition *targetPos;
    struct EntityRotation *targetRot;
    int16_t savedHeading;
    int16_t headingToTarget;
} DialogueEvent;

extern DialogueEvent g_dialogueEvent;

#define g_dialoguePartner (g_dialogueEvent.targetPos)

#define DIALOGUE_TEXT_TABLE g_loadedMessages
#define DLG_KEEP_PLAYER_LOCKED 0x08
#define DLG_KEEP_TARGET_HEADING 0x10
#define DLG_SILENT 0x20
#define PLAYER_ACTION_19_IN_DIALOGUE 0x13
#define PLAYER_ACTION_20_IN_DIALOGUE 0x14

#endif
