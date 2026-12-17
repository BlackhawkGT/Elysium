#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jakko.h"
#include "jakko_step_tables.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
void SetJakkoHitSphere();


/* 0x800E9490 */
uint32_t Jakko_ApplyDamage(Actor *self)
{
    int died;
    uint32_t damage;
    damage = JAKKO_DATA(self)->hit.flags & HIT_DAMAGE;
    if ((damage != 0) && ((JAKKO_DATA(self)->hit.flags & (HIT_BODY | HIT_FROM_PLAYER)) != 0)) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800E980C */
uint32_t Jakko_TakeDamage(Actor *self)
{
    JakkoData *data;
    uint32_t hit;
    uint32_t damage;
    uint32_t result;
    data = JAKKO_DATA(self);
    result = 0;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        if (((hit & 0x6000000) != 0) && ((data->status & 2) == 0)) {
            result = 2;
        } else if ((hit & (HIT_FROM_PLAYER | HIT_ATTACK)) != 0) {
            result = 1;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -(int)damage) != 0) {
            result = 3;
        }
    }
    return result;
}

/* 0x800E7F44 */
void Jakko_RunRiseStep(Actor *self)
{
    uint32_t died;
    int collision;
    died = Jakko_ApplyDamage(self);
    if (died != 0) {
        ENTITY_START_STATE(self, 4);
        Jakko_RunDefeatSequence(self);
        return;
    }
    g_jakkoRiseSteps[(uint8_t)self->step](self);
    MoveEntityByRotation((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y,
                         (int)self->velocity.z);
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
    }
    SetJakkoHitSphere(self, HIT_BODY, 0);
}

/* 0x800E7CC0 */
void Jakko_RunSwoopInStep(Actor *self)
{
    uint32_t died;
    int collision;
    died = Jakko_ApplyDamage(self);
    if (died != 0) {
        ENTITY_START_STATE(self, 4);
        Jakko_RunDefeatSequence(self);
        return;
    }
    g_jakkoSwoopInSteps[(uint8_t)self->step](self);
    MoveEntityByRotation((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y,
                         (int)self->velocity.z);
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
    }
    Jakko_ClampAboveFloor(self, 180);
    SetJakkoHitSphere(self, HIT_BODY, HIT_NO_LOCK_ON);
}

/* 0x800E9690 */
void TurnToFacePoint(Actor *self, EntityPosition *point, int turnSpeed)
{
    int angleLeft;
    uint32_t heading;
    heading = GetHeadingTo(point, &self->position.coordinates);
    angleLeft = TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, turnSpeed);
    if ((uint32_t)(angleLeft + turnSpeed) < (uint32_t)(turnSpeed * 2)) {
        self->rotation.heading = (short)heading;
    }
}

/* 0x800E8240 */
void Jakko_RunCircleStep(Actor *self)
{
    int collision;
    JakkoData *data = JAKKO_DATA(self);
    g_jakkoCircleSteps[self->step](self);
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision != 0) {
            if (collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            if ((data->circleDirection & 0x40) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->circleDirection |= 0x40;
            }
        }
    }
    if ((data->moveFlags & 2) == 0) {
        Jakko_FollowPlayerHeight(self);
        Jakko_ClampAboveFloor(self, 180);
    }
}

/* 0x800E89A0 */
void Jakko_DropToFloor(Actor *self)
{
    uint32_t landed;
    int collision;
    int moved;
    JakkoData *data = JAKKO_DATA(self);
    switch (self->step) {
        case 0:
            self->step = 1;
            self->animation = 2;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 64000;
            data->moveFlags = 0;
            PlaySoundAt(SOUND_JAKKO_DROP, &self->position.coordinates);
        case 1:
            self->position.components.y.parts.units += 32;
            landed = Jakko_ClampAboveFloor(self, 100);
            if (landed != 0) {
                self->step = 2;
            }
            break;
        case 2:
            Jakko_ClampAboveFloor(self, 100);
            break;
    }
    MoveEntityByRotation((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y,
                         (int)self->velocity.z);
    moved = 0;
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        moved = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (moved < 0) {
            self->position.coordinates = self->previousPosition;
        }
    }
    data->dropSpeed += 96;
    if ((15360 < data->dropSpeed) || (moved != 0)) {
        ENTITY_START_STATE(self, 5);
    }
}

/* 0x800E9254 */
void Jakko_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    JakkoData *data = JAKKO_DATA(self);
    if ((data->hit.flags & HIT_BODY) != 0) {
        ENTITY_START_STATE(self, 4);
        self->velocity.z = 0;
        self->velocity.x = 0;
        self->life = 65535;
        Jakko_Die(self);
        return;
    }
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        self->animation = 4;
    }
    self->velocity.y += 64;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((data->contact & 2) != 0) {
        self->velocity.y = 0;
        self->velocity.z = -1024;
        self->state = 2;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    Jakko_MoveWithCollision(self);
}
