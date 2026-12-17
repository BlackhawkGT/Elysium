#include "entity.h"
#include "flag_names.h"
#include "flutter_helm.h"
#include "game_functions.h"
#include "player.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800E8ED0 */
void UpdateFlutterHelm_Stage39(Actor *self)
{
    uint8_t animation;
    int attached;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_flutterHelmStage39CollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        animation = self->spawn.settings.spawnSetting;
        ENTITY_START_STATE(self, 1);
        self->animation = animation;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 1;
    }
    self->animation = self->spawn.settings.spawnSetting;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (int)(signed char)self->spawn.settings.spawnSetting2);
            return;
        }
        StepPrimaryAnimation(self);
    }
}
