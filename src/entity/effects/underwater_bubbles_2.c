#include "game_functions.h"
#include "underwater_bubbles.h"

/* 0x800F0900 */
void UnderwaterBubbles_DrawUntilGone(Model *self, PuffCloud *puffs)
{
    if (puffs->alive)
        DrawUnderwaterBubbles(self, puffs);
    else
        RemoveModel(self);
}
