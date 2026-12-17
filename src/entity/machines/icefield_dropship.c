#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"

/* 0x800F1860 */
void UpdateIcefieldDropship(Actor *self)
{
    int attached;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->state != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        return;
    }
    if (self->variant != 0) {
        self->type = 0x68;
        self->variant = 0;
    }
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    if (self->type == 0x68) {
        SetPrimaryMotionModeBits(self, 1, 0);
        self->type = 0x37;
        self->variant = 1;
    }
    self->animation = 0;
    self->previousAnimation = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->collisionShape = &g_icefieldDropshipCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->flags |= ENTITY_VISIBLE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}
