#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_animation_functions.h"

/* 0x800E9AC4 */
void Data_FlutterFire_Variant1_RunVariantStep(Actor *self)
{
    g_dataFlutterFireVariantSteps[self->variant][self->step](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 24, 256, 0);
    }
}
