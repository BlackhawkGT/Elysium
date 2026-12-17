#include "entity.h"
#include "game_functions.h"
#include "kickable_can_states.h"
#include "player.h"

/* 0x800EDB84 */
void UpdateKickableCan(Model *self)
{
    g_kickableCanStates[self->state](self);
    if (self->flags & ENTITY_VISIBLE) {
        AddShadow((struct EntityBody *)self, 32, 256, 0);
    }
}
