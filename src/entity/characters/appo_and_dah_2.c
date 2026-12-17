#include "appo_and_dah_carried.h"
#include "appo_and_dah.h"
#include "appo_collision_flags.h"
#include "game_functions.h"
#include "game_globals.h"
#include "flag_names.h"
#include "random.h"
#include "sound_names.h"
#include "appo_front_of_base_motion.h"

/* 0x800F4100 */
void AppoAndDah_FrontOfBase_Carried(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    int release;
    signed char shade;
    short cryTimer;
    LongVector throwVelocity;
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_BOUNCES;
        self->phase = 1;
        self->moveHeading = 1;
        if (self->life < 0) {
            self->animation = 4;
        } else {
            self->animation = 3;
        }
        shade = data->frontOfBaseData.frontOfBase.brightness;
        self->tint = shade | (shade << 5) | (shade << 10);
        data->timer = 0;
    }
    if (self->life >= 0) {
        cryTimer = data->timer;
        if (cryTimer == 0) {
            NEXT_RANDOM2();
            if ((g_randomSeed & 0xf) == 0) {
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_CRY, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_CRY, &self->position.coordinates);
                }
                data->timer = 40;
            }
        } else {
            data->timer = cryTimer - 1;
        }
    }
    PlaceLiftedEntity((EntityBody *)self, 0, -24, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_NO_HIT_SPHERE;
        self->moveHeading = 0;
        data->hitHeading = g_playerEntity.rotation.heading;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->routeData.frontOfBase.behavior |= APPO_AND_DAH_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->velocity.x = 0;
        self->acceleration.x = 0;
        self->acceleration.y = 64;
        self->rotation.heading = data->hitHeading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        if (self->life < 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            AppoAndDah_FrontOfBase_TumbleAfterThrow(self);
        } else {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            AppoAndDah_FrontOfBase_LandAfterThrow(self);
        }
    }
    if (self->life < 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 0x1f) == 0) {
            data->frontOfBaseData.frontOfBase.effectRequest = 3;
        }
    }
}
