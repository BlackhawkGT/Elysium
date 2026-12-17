#include "entity.h"
#include "angles.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "norieibi.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F0B5C */
uint32_t Norieibi_Variant1_TakeDamage(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    damage = NORIEIBI_VARIANT_1_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((NORIEIBI_VARIANT_1_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 3);
            return 0xffffffff;
        }
        return 1;
    }
    return 0;
}

/* 0x800EFA80 */
uint32_t Norieibi_MoveWithCollision(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    int collision;
    data->wallHits = 0;
    collision = TestEntityMapCollision((EntityBody *)self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->wallHits |= 4;
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->wallHits |= NORIEIBI_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800EEA14 */
void Norieibi_TurnAway(Actor *self)
{
    int turnLeft;
    uint32_t seed;
    uint32_t turnOffset;
    NorieibiData *data = NORIEIBI_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        turnOffset = (seed & 0x3ff) + ANGLE_135;
        data->goalHeading = self->rotation.heading + turnOffset & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->goalHeading, 16);
    if (turnLeft == 0) {
        self->rotation.heading = data->goalHeading;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, (int)self->velocity.z);
}
