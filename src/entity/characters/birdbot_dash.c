#include "angles.h"
#include "birdbot.h"
#include "entity.h"
#include "game_functions.h"
#include "sound_names.h"

/* 0x800EA014 */
void Birdbot_Variant1_DashAtPlayer(Actor *self)
{
    uint8_t phase;
    uint32_t heading;
    int angleDifference;
    ShortVector position;

    BirdbotDashData *data = (BirdbotDashData *)&self->data;
    phase = self->phase;
    switch (phase) {
        case 0:
            data->moveFlags = 0x20;
            self->velocity.z = 384;
            self->acceleration.z = -48;
            if (data->hitReaction == 2) {
                self->velocity.z = 640;
                PlaySoundAt(0x192, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_BIRDBOT_DASH, &self->position.coordinates);
            }
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            heading = GetHeadingToShort(data->hitPoint, &position.x);
            angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
            if (angleDifference + 1024U < ANGLE_180) {
                self->animation = 24;
                data->timer = 8;
            } else {
                self->animation = 23;
                data->timer = 9;
                self->velocity.z = -self->velocity.z;
                self->acceleration.z = -self->acceleration.z;
            }
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (--data->timer == 0 || (short)(self->velocity.z ^ self->acceleration.z) >= 0) {
                ENTITY_START_PHASE(self, 2);
                data->moveFlags &= ~BIRDBOT_INVULNERABLE;
            }
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
