#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machines_small.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_record.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"

extern void (*g_shoebafunStates[])(Actor *self, ShoebafunData *data);

/* 0x800F08F0 */
void UpdateShoebafun(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_shoebafunStates[self->state](self, SHOEBAFUN_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (int)(signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, (self->scale.x * 3 >> 4), 256, 0);
    }
}
