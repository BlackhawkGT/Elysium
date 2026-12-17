#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "scalar_types.h"
#include "reaverbot_functions.h"
void Giwan_RemoveChildUnits();


/* 0x800EAF84 */
void Giwan_RecallUnits(Actor *self)
{
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 12;
        Giwan_ClearVelocity(self);
        GIWAN_DATA(self)->status |= GIWAN_ALERTED;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (GIWAN_DATA(self)->units != 0) {
            Giwan_RemoveChildUnits(self);
        }
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}
