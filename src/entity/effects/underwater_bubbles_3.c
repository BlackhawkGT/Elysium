#include "underwater_bubbles.h"

/* 0x800F0854 */
void UpdateUnderwaterBubbles(Model *self)
{
    g_underwaterBubblesStates[self->state](self, &((UnderwaterBubbleModel *)self)->bubbles.cloud);
}
