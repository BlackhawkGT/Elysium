#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "juunid_work.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
void Juunid_SwapToModelVariant1();


/* 0x800F3094 */
/* Coordinate offsets wrap to 16 bits before the player-distance test. */
int Juunid_TakeDamage(Model *self)
{
    TwoHitData *data = (TwoHitData *)&self->data;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    uint32_t damage;
    int damageTaken;
    short x;
    short z;
    damage = data->secondHit.flags & HIT_DAMAGE;
    if (damage != 0 && (data->secondHit.flags & HIT_HEAVY) != 0 && AddEntityLife(self, -damage) != 0) {
        ENTITY_START_STATE(self, 2);
        return -1;
    }
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (self->step != 2) {
                z = 0;
                x = 0;
                switch ((self->moveHeading & ANGLE_MASK) >> 10) {
                    case 0:
                        x = self->position.components.x.parts.units - 2432;
                        z = self->position.components.z.parts.units - (motion->pitchSpeed + 384);
                        break;
                    case 1:
                        x = self->position.components.x.parts.units - (motion->pitchSpeed + 384);
                        z = self->position.components.z.parts.units - 384;
                        break;
                    case 2:
                        x = self->position.components.x.parts.units - 384;
                        z = self->position.components.z.parts.units + (short)(motion->pitchSpeed - 2432);
                        break;
                    case 3:
                        x = self->position.components.x.parts.units + (short)(motion->pitchSpeed - 2432);
                        z = self->position.components.z.parts.units - 2432;
                        break;
                }
                if ((uint32_t)(g_player.position.components.x.parts.units - x) < 2816 &&
                    (uint32_t)(g_player.position.components.z.parts.units - z) < 2816) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            damageTaken = damage;
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            ENTITY_START_STATE(self, 2);
            return -1;
        }
        return 1;
    }
    return 0;
}

/* 0x800F2C04 */
void Juunid_StopRolling(Model *self)
{
    uint8_t flags;
    JuunidMotionWork *data = JUUNID_MOTION(self);
    short speed;
    short targetHeading;
    switch (self->phase) {
        case 0:
            self->velocity.z = 0;
            flags = data->behaviorFlags;
            if ((flags & JUUNID_PLAYER_AHEAD) != 0) {
                data->acceleration.x = (uint16_t)(data->pitchSpeed >> 2) * 8;
                if (data->acceleration.x > 1024) {
                    data->acceleration.x = 1024;
                }
                targetHeading = self->moveHeading + ANGLE_90;
                data->acceleration.x = targetHeading - data->acceleration.x;
                data->behaviorFlags &= ~JUUNID_PLAYER_AHEAD;
            } else {
                data->pitchSpeed = 2048 - data->pitchSpeed;
                self->moveHeading = (self->moveHeading - ANGLE_180) & ANGLE_MASK;
                data->acceleration.x = (uint16_t)(data->pitchSpeed >> 2) * 8;
                if (data->acceleration.x > 1024) {
                    data->acceleration.x = 1024;
                }
                targetHeading = self->moveHeading + ANGLE_90;
                data->acceleration.x = targetHeading - data->acceleration.x;
            }
            self->phase = 1;
        case 1:
            break;
        default:
            return;
    }
    data->acceleration.y = 4;
    if (TurnEntityToward((struct EntityBody *)self, data->acceleration.x, 64) == 0) {
        data->acceleration.y--;
    }
    if (self->velocity.x > 0) {
        speed = self->velocity.x - self->travelHeadingData.rollStep;
        self->velocity.x = speed;
        self->rotation.roll += speed;
    } else {
        self->rotation.roll += self->travelHeadingData.rollStep;
        if ((int)(self->rotation.roll & ANGLE_MASK) - self->travelHeadingData.rollStep < 0) {
            self->rotation.roll = 0;
            data->acceleration.y--;
        }
    }
    if ((uint16_t)data->acceleration.z > 64) {
        data->acceleration.z -= 8;
    } else {
        data->acceleration.y--;
        data->acceleration.z = 64;
    }
    if (data->scaleOffset > -474) {
        data->scaleOffset -= 8;
    } else {
        data->acceleration.y--;
        data->scaleOffset = -474;
    }
    Juunid_UpdateScale(self);
    if (data->acceleration.y == 0) {
        if ((self->rotation.heading & ANGLE_MASK) != (self->moveHeading & ANGLE_MASK)) {
            data->acceleration.x = (data->pitchSpeed >> 2) + 1;
        }
        Juunid_SwapToModelVariant1(self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}
