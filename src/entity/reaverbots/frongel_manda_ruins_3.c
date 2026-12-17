#include "angles.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frongel.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800F6C50 */
void Frongel_MandaRuins_KnockedOutOfAir(Actor *self)
{
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->behaviorFlags = 0x4e;
            self->animation = 9;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 384);
            self->acceleration.y = 64;
            self->rotation.heading = data->swingHeight + ANGLE_180;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 8;
                self->phase++;
            }
            break;
    }
    landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            return;
        }
        self->airborne = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        if (self->life < 0) {
            ENTITY_START_STATE(self, 3);
            return;
        }
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}
