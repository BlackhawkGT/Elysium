#include "angles.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "entity_views.h"
#include "game_functions.h"
#include "game_macros.h"
#include "random.h"
#include "servbot_common_callbacks.h"
#include "sound_names.h"

/* 0x800EC110 */
void Servbot_Common_FallForward(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 9;
            SetEyesFrame(self, 6);
            data->animationStartFrameData.animation.animationStartFrame = 14;
            data->moodData.behavior.mood = 0;
            data->moodData.behavior.startled = 1;
            self->velocity.y = -384;
            self->velocity.z = 384;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->rotation.heading = data->headingData.heading + ANGLE_180;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (FallAndBounceOnGround(self, self->rotation.heading) != 0) {
                self->animation = 10;
                PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
                self->velocity.z = 0;
                self->airborne = 0;
                data->animationStartFrameData.animation.animationStartFrame &= 0xf1;
                data->moodData.behavior.mood = 2;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                data->moveHeadingData.stateTimer = (signed char)g_servbotLyingTimes[NEXT_RANDOM2() & 0xf];
            }
            break;
        case 3:
            if (--data->moveHeadingData.stateTimer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            if (self->life < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EC490 */
void Servbot_Common_KnockedBackAfterDefeat(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    self->animation = 16;
    SetEyesFrame(self, 6);
    data->animationStartFrameData.animation.animationStartFrame = 14;
    data->moodData.behavior.mood = 0;
    data->moodData.behavior.startled = 1;
    self->velocity.y = -192;
    self->velocity.z = -256;
    *(volatile uint16_t *)(&self->acceleration.y) = 64;
    self->rotation.heading = data->headingData.heading;
    self->airborne = 1;
    self->step = 8;
    ENTITY_START_PHASE(self, 1);
    Pig_Variant1_KnockedBack(self);
}

#include "entity_stats.h"
#include "game_globals.h"
#include "hit_record.h"
#include "flag_names.h"

/* 0x800EB684 */
void Servbot_UpdateHitSpheres(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    EntityStats *stats;
    short damage;
    uint8_t strength;
    uint32_t hitClass;
    uint32_t hitKind;
    uint32_t bit31Flag;
    uint32_t sphereFlags;
    short center[3];

    data->parentData.shooter.hit.x = self->previousPosition.x.parts.units;
    data->parentData.shooter.hit.z = self->previousPosition.z.parts.units;
    data->parentData.shooter.hit.flags = 0;
    stats = g_entityStats[self->type] + self->variant;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    if (data->shooterFlagsData.shooter.shooterPhase == 1) {
        damage = stats->contactDamage;
        hitClass = HIT_CLASS_ENEMY;
        hitKind = HIT_BODY | HIT_KNOCKDOWN;
        bit31Flag = 0x80000000;
        sphereFlags = HIT_COMPARE_STRENGTH;
        strength = stats->hitStrength;
        center[1] -= 48;
    } else if (data->shooterFlagsData.shooter.shooterPhase == 2) {
        damage = stats->contactDamage;
        hitClass = HIT_CLASS_ENEMY;
        hitKind = HIT_BODY;
        bit31Flag = 0;
        sphereFlags = HIT_NO_LOCK_ON;
        strength = stats->hitStrength;
    } else if (data->shooterFlagsData.shooter.shooterPhase != 3) {
        return;
    } else {
        hitClass = 0x200000;
        hitKind = HIT_FROM_PLAYER;
        bit31Flag = 0x80000000;
        damage = stats->shotDamage;
        sphereFlags = HIT_NO_LOCK_ON;
        strength = 0;
    }
    AddHitSphere(center, &data->parentData.shooter.hit,
                 ((uint32_t)self->index << 24 | hitClass | sphereFlags) |
                     (((uint32_t)strength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x0001ffffu) | 0xc,
                 damage | (bit31Flag | hitKind));
}