#include "ps1_libgte.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "object_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FAE90 */
void SpinningBladeTrap_ToggleTargetHeading(Model *self, SpinningBladeTrapData *track)
{
    short *target;
    int heading;
    self->velocity.z = 0;
    self->travelHeadingData.reversed ^= 1;
    if (self->travelHeadingData.reversed == 0) {
        target = &track->endX;
    } else {
        target = (short *)&track->startX;
    }
    heading = ratan2(self->position.components.x.parts.units - target[0],
                     self->position.components.z.parts.units - target[1]);
    self->moveHeading = (uint16_t)heading & ANGLE_MASK;
}
