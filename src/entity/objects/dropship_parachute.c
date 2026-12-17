#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "struct_copies.h"
#include "dropship_parachute.h"
#include "common_entity_dispatchers.h"
#include "entity_animation_functions.h"

/* 0x800E8A94 */
void UpdateDropshipParachute(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_dropshipParachuteStates[self->state](self, DROPSHIP_PARACHUTE_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E8B5C */
void DropshipParachute_Init(Actor *self, DropshipParachuteData *data)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->scale.x = 256;
        self->scale.y = 256;
        self->scale.z = 256;
        data->height = 768;
    } else {
        data->height = 1536;
    }
    self->position.components.x.value = data->parent->position.components.x.value;
    self->position.components.y.value = data->parent->position.components.y.value - (short)data->height * 0x10000;
    self->position.components.z.value = data->parent->position.components.z.value;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800E8C24 */
void DropshipParachute_FollowParent(Actor *self, DropshipParachuteData *data)
{
    self->position.components.x.value = data->parent->position.components.x.value;
    self->position.components.y.value = data->parent->position.components.y.value - (short)data->height * 0x10000;
    self->position.components.z.value = data->parent->position.components.z.value;
}

extern ParachuteCordAction g_parachuteCordStates[];

/* 0x800EB6FC */
void UpdateParachuteCord(Unit *self)
{
    g_parachuteCordStates[self->state](self, PARACHUTE_CORD_DATA(self));
}
