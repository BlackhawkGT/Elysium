#include "state_tables.h"
#include "underwater_bubble_work.h"
#include "underwater_bubbles.h"

void UnderwaterBubbles_Init(Model *self, PuffCloud *puffs);
void UnderwaterBubbles_DrawUntilGone(Model *self, PuffCloud *puffs);

/* 0x800FB8A0 in DAT/ST36T.BIN */
UnderwaterBubbleStateFunc g_underwaterBubblesStates[] = {
    UnderwaterBubbles_Init,
    UnderwaterBubbles_DrawUntilGone,
};

/* JP 0x800FE3B8; US 0x800FF714 in DAT/ST38T.BIN */
int16_t g_unusedElectricBallHalfwords[6] = { -8, 8, -8, 8, -8, 8 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_underwater_bubbles_3_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {"DAT/ST35T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {"DAT/ST36T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {"DAT/ST37T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {"DAT/ST38T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {"DAT/ST38T.BIN", (void *)&g_unusedElectricBallHalfwords, sizeof(g_unusedElectricBallHalfwords)},
    {"DAT/ST50T.BIN", (void *)&g_underwaterBubblesStates, sizeof(g_underwaterBubblesStates)},
    {0},
};
