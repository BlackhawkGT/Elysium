#include "ps1_libc.h"
#include "pig_behavior.h"
#include "angles.h"
#include "carryable_actor_data.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "weapon_functions.h"
#include "sound_names.h"

/* 0x800EAD4C */
int Pig_CheckPartnerNear(Actor *self)
{
    EntityHeader *partner;
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        partner = GetEntityByHandle(self->spawn.settings.spawnSetting);
        if (partner->state == 1 &&
            (unsigned int)GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)partner) <= 2048) {
            self->step = 7;
            self->phase = 0;
            return 1;
        }
    }
    return 0;
}

/* 0x800E9A5C */
void Pig_Wander(Actor *self)
{
    int turnLeft;
    int turnSize;
    uint8_t wanderTime;
    uint32_t random;
    int16_t timer;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    switch (self->phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = -32;
            self->animation = 0;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            random = NEXT_RANDOM2();
            wanderTime = (uint8_t)g_pigWanderTimes[random & 0xf];
            random = NEXT_RANDOM2();
            data->headingData.bytes.action = (0xaaaaaaaau >> (random & 0x1f)) & 1;
            random = NEXT_RANDOM2();
            data->timerData.timer = (signed char)wanderTime;
            data->moveHeadingData.moveHeading = random & 0x1ff;
            data->moveHeadingData.moveHeading = data->headingData.bytes.action != 0
                                                    ? data->moveHeadingData.moveHeading
                                                    : -data->moveHeadingData.moveHeading;
            data->moveHeadingData.moveHeading += self->rotation.heading;
            self->phase++;
            break;
        case 1:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                data->moveHeadingData.moveHeading = data->headingData.bytes.action != 0 ? 2047 : -2047;
                data->moveHeadingData.moveHeading =
                    self->rotation.heading + data->moveHeadingData.moveHeading & ANGLE_MASK;
                data->timerData.timer += 64;
                self->phase++;
            }
            break;
        case 2:
            break;
        default:
            break;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, data->moveHeadingData.moveHeading, 32);
    turnSize = abs(turnLeft);
    if (turnSize > 32) {
        if (turnLeft > 0) {
            self->animation = 6;
        } else {
            self->animation = 5;
        }
    } else {
        self->animation = 0;
    }
    data->animationStartFrameData.animation.animationStartFrame = self->animationPose;
    if ((data->timerData.timer & 0x1f) == 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 2) != 0) {
            PlaySoundAt(SOUND_PIG_OINK, &self->position.coordinates);
        }
    }
    timer = --data->timerData.timer;
    if (timer == -1) {
        self->step = 0;
        self->phase = 0;
    }
    WakePigNearPlayer(self);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}
