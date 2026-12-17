#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "entity_dispatch.h"

extern ModelFunc g_damagedShipSmokeStates[];

/* 0x800F7598 */
void UpdateDamagedShipSmoke(Model *self)
{
    ENTITY_HANDLER(self, g_damagedShipSmokeStates, state)(self);
}
