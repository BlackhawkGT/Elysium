#include "entity.h"
#include "game_functions.h"
#include "geetz_wingtip_trail_states.h"

/* 0x800F05CC */
void UpdateGeetzWingtipTrail(Model *self)
{
    g_geetzWingtipTrailStates[self->state](self, (GeetzWingtipTrailWork *)&self->rotation);
    if (self->spawn.wingtip->removeTrail)
        RemoveModel(self);
}
