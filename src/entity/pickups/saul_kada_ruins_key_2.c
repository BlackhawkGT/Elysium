#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "entity_dispatch.h"

extern ModelFunc g_ruinsItemInHandStates[];

/* 0x800F0394 */
void UpdateRuinsItemInHand(Model *self)
{
    ENTITY_HANDLER(self, g_ruinsItemInHandStates, state)(self);
}
