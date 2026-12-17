#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "entity_dispatch.h"

extern ModelFunc g_seraSceneSparksStates[];

/* 0x800EF398 */
void UpdateSeraSceneSparks(Model *self)
{
    ENTITY_HANDLER(self, g_seraSceneSparksStates, state)(self);
}
