#include "frame_counter.h"
#include "appo_and_dah.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "appo_collision_flags.h"
#include "angles.h"
#include "character_functions.h"
#include "appo_front_of_base_motion.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F4D50 */
uint32_t AppoAndDah_ApplyDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    int died;
    uint32_t lifeLost;
    AppoAndDahData *data;
    hit = APPO_AND_DAH_DATA(self)->hitData.hit.flags;
    damage = hit & HIT_DAMAGE;
    data = APPO_AND_DAH_DATA(self);
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->hitHeading = data->attackerHeading;
            self->tint = ENTITY_TINT_FLASH;
            lifeLost = damage;
            if ((hit & (HIT_HEAVY | HIT_FROM_PLAYER)) != 0) {
                AdjustReputation(-500);
            }
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            data->frontOfBaseData.frontOfBase.brightness = 8;
            SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_DOWN);
            return 0xffffffff;
        }
        if (lifeLost != 0) {
            return 1;
        }
    }
    if ((hit & HIT_TOUCH) != 0) {
        data->hitHeading = data->attackerHeading;
        return 2;
    }
    return 0;
}

/* 0x800F4E30 */
uint32_t AppoAndDah_FrontOfBase_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    data->routeData.frontOfBase.contact = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_Z;
        }
        if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_FLOOR;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne == 0) {
        if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_STICKS_TO_FLOOR) != 0) {
            self->position.components.y.parts.units = (short)result;
            return 0;
        }
        if (16 < result - self->position.components.y.parts.units) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_LEFT_FLOOR;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->routeData.frontOfBase.behavior & APPO_AND_DAH_BOUNCES) == 0) &&
        ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_FLOOR;
    }
    return 0;
}

/* 0x800F473C */
void AppoAndDah_FrontOfBase_TumbleAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    Unit *puff;
    if (data->hitData.hit.flags & HIT_BODY) {
        self->rotation.heading += ANGLE_180;
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        AdjustReputation(-500);
    }
    switch (self->phase) {
        case 0:
            self->rotation.pitch += ANGLE_45;
            if (AppoAndDah_FrontOfBase_FallAndBounce(self, self->rotation.heading) != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->acceleration.z = 32;
                self->velocity.y = 0;
                data->routeData.frontOfBase.behavior =
                    (data->routeData.frontOfBase.behavior | APPO_AND_DAH_STICKS_TO_FLOOR) & ~APPO_AND_DAH_BOUNCES;
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 1:
            self->rotation.pitch += ANGLE_45;
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y,
                                  self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if ((g_frameCounter & 1) && (puff = CreateCommonUnit()) != 0) {
                puff->flags = 1;
                puff->type = 0;
                puff->variant = 3;
                puff->spawnFlags |= 6;
                puff->position.x = self->position.components.x.parts.units;
                puff->position.y = self->position.components.y.parts.units;
                puff->position.z = self->position.components.z.parts.units;
                puff->spawn.values.spawnValue = 0x40;
            }
            if (self->velocity.z > -256) {
                if ((short)(self->rotation.pitch & ANGLE_MASK) > ANGLE_180) {
                    self->rotation.heading -= ANGLE_90;
                    self->animation = 14;
                    self->velocity.x = self->velocity.z;
                    self->acceleration.x = self->acceleration.z;
                } else {
                    self->rotation.heading += ANGLE_90;
                    self->animation = 15;
                    self->velocity.x = -self->velocity.z;
                    self->acceleration.x = -self->acceleration.z;
                }
                self->velocity.z = 0;
                self->acceleration.z = 0;
                self->rotation.pitch = 0;
                self->phase = 2;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x,
                                  self->velocity.y, 0);
            self->velocity.x += self->acceleration.x;
            if (self->acceleration.x > 0) {
                if (self->velocity.x >= 0) {
                    self->phase = 3;
                }
            } else {
                if (self->velocity.x <= 0) {
                    self->phase = 3;
                }
            }
            break;
        case 3:
            data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_STICKS_TO_FLOOR;
            if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                ENTITY_START_STATE(self, 0x203);
            } else {
                ENTITY_START_STATE(self, 2);
            }
            return;
    }
    AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((data->routeData.frontOfBase.contact & (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) &&
        (signed char)self->airborne != 0) {
        g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        if (g_randomSeed & 1) {
            self->rotation.heading +=
                (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
        } else {
            self->rotation.heading -=
                (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
        }
        self->velocity.z >>= 1;
        self->velocity.y = -512;
        PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
    }
    if ((signed char)self->airborne == 0) {
        if ((uint16_t)(self->position.components.x.parts.units - 4864) < 1024 &&
            (uint16_t)(self->position.components.z.parts.units + 768) < 1104) {
            SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
            if (self->variant != 0 && IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) == 0) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
        }
    }
}

/* 0x800F4350 */
void AppoAndDah_FrontOfBase_LandAfterThrow(Actor *self)
{
    Unit *puff;
    uint32_t landed;
    int i;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if ((APPO_AND_DAH_DATA(self)->hitData.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        AdjustReputation(-500);
    }
    switch (self->phase) {
        case 0:
            landed = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->acceleration.z = 32;
                self->velocity.y = 0;
                data->routeData.frontOfBase.behavior =
                    (data->routeData.frontOfBase.behavior | APPO_AND_DAH_STICKS_TO_FLOOR) & ~APPO_AND_DAH_BOUNCES;
                self->phase++;
                self->animation = 7;
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
            }
            break;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (puff = CreateCommonUnit(), puff != 0)) {
                puff->flags = 1;
                puff->type = 0;
                puff->variant = 3;
                puff->spawnFlags |= 6;
                puff->position.x = self->position.components.x.parts.units;
                puff->position.y = self->position.components.y.parts.units;
                puff->position.z = self->position.components.z.parts.units;
                puff->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    ENTITY_START_STATE(self, 0x203);
                } else {
                    for (i = 0; i < 11; i++) {
                        if (g_appoAndDahEscortRoute[i].x[self->variant] > self->position.components.x.parts.units) {
                            data->routeData.frontOfBase.routePoint = (char)i;
                            data->frontOfBaseData.frontOfBase.previousRoutePoint = (char)i;
                            break;
                        }
                    }
                    if (i == 11) {
                        data->routeData.frontOfBase.routePoint = 8;
                        data->frontOfBaseData.frontOfBase.previousRoutePoint = 5;
                    }
                    ENTITY_START_STATE(self, 1);
                }
                data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_STICKS_TO_FLOOR;
            }
    }
    AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((data->routeData.frontOfBase.contact & (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) !=
        0) {
        if ((signed char)self->airborne != 0) {
            g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            if ((g_randomSeed & 1) != 0) {
                self->rotation.heading +=
                    (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
            } else {
                self->rotation.heading -=
                    (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
            }
            self->velocity.z >>= 1;
            self->velocity.y = -512;
            PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
        }
    }
    if ((signed char)self->airborne != 0) {
        return;
    }
    if (((((uint16_t)(self->position.components.x.parts.units - 4864) < 1024) &&
          ((uint16_t)(self->position.components.z.parts.units + 768U) < 1104)) &&
         (SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), self->variant != 0)) &&
        (i = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), i == 0)) {
        SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
    }
}
