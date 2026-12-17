#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "ganburi_limb_steps.h"
#include "models_props.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"

/* 0x800F28EC */
void GanburiLimb_RunStep(Model *self)
{
    unsigned damage;
    GanburiLimbData *data = GANBURI_LIMB_DATA(self);
    g_ganburiLimbSteps[self->step](self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage))
            ENTITY_START_STATE(self, 2);
    }
}
