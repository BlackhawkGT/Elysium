#include "angles.h"
#include "boss_master_tables.h"
#include "entity_animation_functions.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "sera.h"

CollisionShape g_elysiumShuttleCollisionShape = { -384, 384, -1024, 1024, -384, 384 };

/* 0x800F8710 */
void ElysiumShuttle_StayTiltedUp(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_elysiumShuttleCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->scale.z = 128;
        self->scale.y = 128;
        self->scale.x = 128;
        self->rotation.pitch = ANGLE_270;
        self->rotation.roll = 0;
        self->airborne = 1;
    }
}

/* 0x800F860C */
void ElysiumShuttle_BobUntilTold(Actor *self)
{
    int attached;
    SceneBobAndFadeData *data = (SceneBobAndFadeData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_elysiumShuttleCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            data->restY = self->position.components.y.value;
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                self->position.components.y.value =
                    data->restY + (short)rcossin_tbl[((*(uint32_t *)&data->bobAngle) * 0x20) & 0x1fe0] * 0x400;
                (*(uint32_t *)&data->bobAngle) = *(uint32_t *)data + 1;
                return;
            }
            ENTITY_START_STATE(self, 2);
            self->position.components.y.value = data->restY;
            (*(uint32_t *)&data->bobAngle) = 0;
            break;
        case 2:
        default:
            break;
    }
}

/* 0x800F852C */
void ElysiumShuttle_Bob(Actor *self)
{
    /* The bobbing counter keeps counting past one full turn; only the table index wraps. */
    SceneBobAndFadeData *data;
    int attached;
    data = (SceneBobAndFadeData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_elysiumShuttleCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            (*(uint32_t *)&data->bobAngle) = 0;
            data->restY = self->position.components.y.value;
            break;
        case 1:
            self->position.components.y.value =
                (int)data->restY + (short)rcossin_tbl[((*(uint32_t *)&data->bobAngle) * 0x20) & 0x1fe0] * 0x400;
            (*(uint32_t *)&data->bobAngle) = *(uint32_t *)data + 1;
            break;
    }
}

/* 0x800F8464 */
void UpdateElysiumShuttle(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_elysiumShuttleKinds[(signed char)self->spawn.settings.spawnSetting](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
            return;
        }
        StepPrimaryAnimation(self);
    }
}
