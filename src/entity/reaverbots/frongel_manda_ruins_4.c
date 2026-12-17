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
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800F8D6C */
void Frongel_Variant1_KnockedBack(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->swingBits = 0x4e;
            self->animation = 7;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 256);
            self->airborne = 1;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 8;
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
