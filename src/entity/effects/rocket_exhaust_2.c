#include "common_entity_dispatchers.h"
#include "entity_dispatch.h"

extern ModelFunc g_rocketExhaustStates[];

/* 0x800EBBA4 */
void UpdateRocketExhaust(Model *self)
{
    ENTITY_HANDLER(self, g_rocketExhaustStates, state)(self);
}
