#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "entity_dispatch.h"

extern ModelFunc g_flickeringBarrierStates[];

/* 0x800EFBE8 */
void UpdateFlickeringBarrier(Model *self)
{
    ENTITY_HANDLER(self, g_flickeringBarrierStates, state)(self);
}
