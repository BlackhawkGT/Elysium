#include "player.h"
#include "underwater_bubbles.h"

/* 0x800F0890 */
void UnderwaterBubbles_Init(Model *self, PuffCloud *puffs)
{
    int i;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 7; i >= 0; i--) {
        puffs->positions[i].life = 0;
    }
    puffs->spawned = 0;
    puffs->alive = 0;
    DrawUnderwaterBubbles(self, puffs);
    self->state++;
}
