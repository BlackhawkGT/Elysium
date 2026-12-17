#include "frame_counter.h"
#include "angles.h"
#include "appo_and_dah.h"
#include "appo_collision_flags.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "appo_front_of_base_motion.h"
#include "sound_names.h"
#include "entity_allocators.h"
uint32_t AppoAndDah_AdvanceQueuedMove();


/* 0x800F3B40 */
void AppoAndDah_FrontOfBase_WaitAtRouteEnd(Actor *self)
{
    uint32_t arrivedSecond;
    int variant;
    int result;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_STICKS_TO_FLOOR;
        variant = self->variant;
        ENTITY_START_PHASE(self, 1);
        self->moveHeading = 0;
        self->airborne = 0;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        self->rotation.pitch = 0;
        self->rotation.roll = 0;
        arrivedSecond = variant != IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
        result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
        if (result != 0) {
            if (arrivedSecond == 0) {
                self->animation = 27;
                self->rotation.heading = 1866;
                data->frontOfBaseData.frontOfBase.animationStartFrame = 21;
            } else {
                self->animation = 25;
                self->rotation.heading = 182;
                data->frontOfBaseData.frontOfBase.animationStartFrame = 38;
            }
            self->position.components.x.parts.units = g_appoAndDahEscortRoute[13].x[arrivedSecond];
            self->position.components.z.parts.units = g_appoAndDahEscortRoute[13].z[arrivedSecond];
            self->position.components.y.parts.units = -512;
            if (self->variant == 0) {
                data->frontOfBaseData.frontOfBase.checkCollision = 1;
            }
        } else {
            self->animation = 0;
            self->position.components.x.parts.units = g_appoAndDahEscortRoute[12].x[arrivedSecond];
            self->position.components.z.parts.units = g_appoAndDahEscortRoute[12].z[arrivedSecond];
            data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_IGNORES_DAMAGE;
        }
    }
    result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
    if (result != 0) {
        result = IsPlayerStandingOnEntity(self);
        self->spawn.settings.spawnSetting = (char)result;
        return;
    }
    result = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((EntityBody *)self, result, 256);
}

/* 0x800F2A18 */
void AppoAndDah_FrontOfBase_KnockedDown(Actor *self)
{
    uint16_t hitHeading;
    short knockback;
    int damage;
    Unit *dust;
    int headingGap;
    short backSpeed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch ((uint8_t)(self->phase)) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->animation = 7;
            hitHeading = data->hitHeading;
            headingGap = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if (ANGLE_360 < headingGap + 2048U) {
                headingGap = (-headingGap ^ 0xfffU) + 1;
            }
            if (headingGap + 1024U < ANGLE_180) {
                self->rotation.heading = hitHeading;
                data->hitHeading = 0;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                data->hitHeading = ANGLE_180;
                self->animation = 6;
            }
            damage = data->hitData.hit.flags & HIT_DAMAGE;
            if (damage > 48) {
                damage = 48;
            }
            if (damage < 16) {
                damage = 16;
            }
            knockback = (short)(damage << 4);
            backSpeed = -knockback;
            self->velocity.z = backSpeed;
            self->acceleration.z = 32;
            self->velocity.x = 0;
            if (self->airborne != 0) {
                self->velocity.y -= knockback;
            } else {
                self->velocity.y = backSpeed;
            }
            self->airborne = 1;
            self->acceleration.y = 64;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
        case 1:
            damage = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading - (int)data->hitHeading);
            if (damage != 0) {
                self->airborne = 0;
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->velocity.y = 0;
                self->phase++;
                data->routeData.frontOfBase.behavior &= ~(APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES);
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading - (int)data->hitHeading, 0,
                                  0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (dust = CreateCommonUnit(), dust != 0)) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->frontOfBaseData.frontOfBase.blinkTimer = 64;
                headingGap = IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                if (headingGap != 0) {
                    ENTITY_START_STATE(self, 0x203);
                    return;
                }
                if ((((uint16_t)self->position.components.x.parts.units - 2560U) < 1536) &&
                    ((uint16_t)(self->position.components.z.parts.units + 2816U) < 2560)) {
                    self->rotation.heading = ANGLE_90;
                    data->frontOfBaseData.frontOfBase.previousRoutePoint = 3;
                    data->routeData.frontOfBase.routePoint = 3;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                if ((g_randomSeed & 7) != 0) {
                    for (headingGap = 11; headingGap != 0; headingGap--) {
                        if (g_appoAndDahEscortRoute[headingGap].x[self->variant] <
                            self->position.components.x.parts.units) {
                            data->routeData.frontOfBase.nextRoutePoint = (char)headingGap;
                            break;
                        }
                    }
                    if (headingGap == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = 1;
                    }
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F1BAC */
void AppoAndDah_FrontOfBase_WalkToNextRoutePoint(Actor *self)
{
    EntityPosition target;
    int heading;
    uint8_t *variant;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    variant = &self->variant;
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->routeData.frontOfBase.nextRoutePoint =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.routePoint]
                    .next[g_randomSeed &
                          g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.routePoint].mask];
            /* The target fractions and Y are left unchanged. */
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            if (target.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            break;
        case 1:
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (target.x.parts.units < self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
                return;
            }
            break;
        case 2:
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (target.x.parts.units > self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
                return;
            }
            break;
    }
}

/* 0x800F57EC */
void AnimateAppoAndDahParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F5DC0 */
void AppoAndDah_Variant2_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F6954 */
void AppoAndDah_Variant4_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F6414 */
void AppoAndDah_Variant3_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}
