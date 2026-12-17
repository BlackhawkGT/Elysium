#include "bonne_drache_pokte_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"

/* 0x800EF830 */
void UpdateBonneDrache_Pokte(Model *self)
{
    g_bonneDrachePokteStates[self->state](self, BONNE_DRACHE_DATA(self), &g_eventScene);
    if (self->flags & ENTITY_ACTIVE) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
}
