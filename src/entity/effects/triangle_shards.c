#include "common_entity_dispatchers.h"
#include "entity.h"
#include "game_functions.h"

extern UnitFunc g_groundDebrisStates[];

/* 0x800F2BF8 */
void UpdateGroundDebris(Unit *self)
{
    g_groundDebrisStates[self->state](self);
}
