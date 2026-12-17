#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "wrapped_weapon_updates.h"

/* 0x800EC360 */
SceneObject *Golbesh_FireFreezingSpray(Actor *self, uint32_t extraPitch, int extraHeading, int alternate)
{
    SceneObject *shot;
    shot = Golbesh_SpawnFlameSpray(self, extraPitch, extraHeading, alternate);
    if (shot != 0) {
        if (self->moveHeading != 0) {
            shot->variant = 0x81;
        } else {
            shot->variant = 0x80;
            self->moveHeading = 24;
        }
    }
    return shot;
}

/* 0x800EB2A4 */
int Horokko_ApplyHitDamage(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hit;
    int damage;
    int lifeLost;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->turnSpeed = data->hitHeading;
            data->hitsLeft--;
            self->tint = ENTITY_TINT_FLASH;
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            lifeLost = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->turnSpeed = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0 || data->hitsLeft <= 0) {
            self->step = 11;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}

/* 0x800E9F30 */
int JumpingHorokko_ApplyHitDamage(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hit;
    int damage;
    int lifeLost;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->turnSpeed = data->hitHeading;
            data->hitsLeft--;
            self->tint = ENTITY_TINT_FLASH;
            self->step = 14;
            ENTITY_RESET_PHASE(self);
            lifeLost = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->turnSpeed = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 15;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 16;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0 || data->hitsLeft <= 0) {
            self->step = 15;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}
