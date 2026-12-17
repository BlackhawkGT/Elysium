#include "joe_retained.h"
#include "entity.h"
#include "event_scene_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "player.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800F0E80 */
void UpdateJoe_Retained(Actor *self)
{
    JoeRetainedData *track = (JoeRetainedData *)&self->data;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    track->previousPose = self->animationPose;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(track, &track->spare[9]);
        self->collisionShape = &g_joeUnusedCollisionShape;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        self->animation = self->spawn.settings.spawnSetting3;
        track->talking = 0;
        track->previousPose = 0;
        track->animationStartFrame = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->turnSpeed = 0;
        self->pitchSpeed = 0;
        self->turnAcceleration = 0;
        self->pitchAcceleration = 0;
        InitializeDualMotionTrack(track, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
    g_joeUnusedStates[(signed char)self->spawn.settings.spawnSetting](self, (uint8_t *)track, (uint8_t *)&g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != (signed char)self->spawn.settings.spawnSetting3) {
            self->animation = self->spawn.settings.spawnSetting3;
        }
        AdvanceFaceAnimation(self, &track->face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, track->animationStartFrame);
        } else if ((track->talking & 1) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, track->previousPose);
        } else {
            StepPrimaryAnimation(self);
        }
        QueueCollisionProbe(self, 1, -1, 0);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x80100EE4, 0x80100F0C */
CollisionShape g_joeUnusedCollisionShape = { -32, 32, -160, 0, -32, 32 };
