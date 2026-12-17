#include "entity.h"
#include "effects_small.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "player_functions.h"
#include "flag_names.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "position_math_functions.h"

/* 0x8010A278 */
uint32_t HunterSeekerMissile_SeekLockedTarget(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int timeLeft;
    int flash;
    short speed;
    EntityBody *target;
    Model *model;
    if ((self->hit.flags & HIT_BODY) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (data->counter != 0) {
        data->counter--;
    }
    target = (EntityBody *)player->lockOnTarget;
    if (target != 0 && player->lockOnBlocked == 0) {
        self->aimOffset.x = player->lockOnAimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = player->lockOnAimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = player->lockOnAimPoint.z - target->position.components.z.parts.units;
        if (SteerTowardTarget(self, target, 32, 2) != 0 && data->counter == 0) {
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x18;
                model->spawnFlags |= 5;
                model->position.coordinates = self->position.coordinates;
                COPY_FACING(model->rotation, self->rotation);
                data->counter = 8;
            }
        }
    }
    self->tint = ENTITY_TINT_NORMAL;
    timeLeft = --data->range;
    if (timeLeft != 0) {
        flash = 0;
        if (timeLeft < 32) {
            flash = timeLeft & 1;
        } else if (timeLeft < 64) {
            if ((timeLeft & 2) != 0) {
                flash = 1;
            }
        } else if (timeLeft < 96) {
            if ((timeLeft & 4) != 0) {
                flash = 1;
            }
        }
        if (flash != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_HUNTER_SEEKER_BLINK, &self->position.coordinates);
        }
        if (self->velocity.z != 0) {
            speed = self->velocity.z + 32;
            self->velocity.z = speed;
            if (speed > 0) {
                self->velocity.z = 0;
            } else {
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, speed);
            }
        }
        if (TestEntityMapCollision((EntityBody *)self) < 0) {
            MoveEntityWithMapCollision((EntityBody *)self);
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 1;
}
