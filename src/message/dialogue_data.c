#include "dialogue_states.h"
#include "scalar_types.h"
#include "state_tables.h"

void TalkToCharacter(DialogueEvent *talk);
void ShowDialogueText(DialogueEvent *dialogue);
void WaitThenShowDialogueText(DialogueEvent *dialogue);
void PauseThenShowDialogueText(DialogueEvent *dialogue);

/* 0x800DC1F4 */
void (*g_dialogueStates[])(DialogueEvent *dialogue) = {
    TalkToCharacter, ShowDialogueText, WaitThenShowDialogueText, ShowDialogueText, PauseThenShowDialogueText,
};

/* 0x800E0A20 */
EntityPosition g_dialogueTargetPoint = { { 0 }, { 0 }, { 0 } };

/* 0x800E0A2C */
/* Padding so the next variable starts on an 8-byte boundary. */
uint32_t g_dialogueTargetPointPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_message_dialogue_data[] = {
    {"COMMON/GAME.BIN", &g_dialogueTargetPoint, sizeof(g_dialogueTargetPoint)},
    {0},
};
