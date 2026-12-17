#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "kuruguru_helpers.h"
#include "player_struct.h"
#include "reaverbot_functions.h"
#include "struct_copies.h"

/* 0x800EDCF4 */
void Kuruguru_Held(Actor *self)
{
    int release;
    LongVector throwVelocity;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        self->tint = ENTITY_TINT_NORMAL;
        data->status = 0x41;
        self->phase = 1;
        self->animation = 6;
        ResetScale(self);
        data->flags = 0;
        self->rotation.pitch = 0;
        if ((signed char)g_player.underwater != 1) {
            self->spawn.settings.spawnSetting = 3;
        } else {
            self->spawn.settings.spawnSetting = 1;
        }
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~KURUGURU_NO_HIT_SPHERE;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
        data->moveHeading = g_player.rotation.heading;
        if (release == 1) {
            if ((signed char)g_player.underwater != 1) {
                BuildOrientationFromVector(&throwVelocity, 0, -512, -640);
            } else {
                BuildOrientationFromVector(&throwVelocity, 0, -256, -320);
            }
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->status |= KURUGURU_HURTS_ON_TOUCH;
        } else if ((signed char)g_player.underwater != 1) {
            self->velocity.y = -768;
            self->velocity.z = -64;
        } else {
            self->velocity.y = -384;
            self->velocity.z = -32;
        }
        if ((signed char)g_player.underwater != 1) {
            self->acceleration.y = 64;
            self->pitchSpeed = 112;
        } else {
            self->acceleration.y = 32;
            self->pitchSpeed = 56;
        }
        self->rotation.heading = data->moveHeading;
        self->pitchAcceleration = 0;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Kuruguru_TumbleAfterThrow(self);
    }
}
