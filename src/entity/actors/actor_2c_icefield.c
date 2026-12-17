#include "actor_2c_icefield.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800F1494 */
void UpdateBirdbot(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->state == 0)
        Birdbot_Setup(self);
    else
        Birdbot_Animate(self);
}

/* 0x800F150C */
void Birdbot_Setup(Actor *self)
{
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->collisionShape = &g_actor2CCollisionShape;
    self->extraCollisionShapes = 0;
    ZeroWordRange(&self->data.words[0], &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
}
