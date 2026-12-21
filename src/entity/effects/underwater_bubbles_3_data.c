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
