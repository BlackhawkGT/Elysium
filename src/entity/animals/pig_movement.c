#include "carryable_actor_data.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "pig_movement.h"
#include "scalar_types.h"

/* 0x800EACF8 */
void WakePigNearPlayer(Actor *self)
{
    int outOfView;
    outOfView = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 1408, 1024);
    if (outOfView == 0 && self->variant != 2) {
        self->step = 4;
        self->phase = 0;
    }
}
