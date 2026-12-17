#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_animation_functions.h"

/* 0x801E0ED0 */
void UpdateWeaponDevelopmentPreview(Actor *self)
{
    uint8_t state;
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->flags |= ENTITY_VISIBLE | ENTITY_NO_FOG;
        SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
        state = self->state;
        self->spawn.values.spawnValue2 = 0;
        self->state = state + 1;
    }
    if ((uint16_t)self->spawn.values.spawnValue2 <= 30) {
        self->spawn.values.spawnValue2 += g_ticksPerFrame;
    } else {
        self->rotation.heading = (self->rotation.heading + 32U) & ANGLE_MASK;
    }
    StepPrimaryAnimation(self);
}
