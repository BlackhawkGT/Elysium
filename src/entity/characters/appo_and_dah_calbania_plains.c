#include "angles.h"
#include "appo_and_dah.h"
#include "appo_calbania_state.h"
#include "appo_collision_flags.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "state_tables.h"

/* 0x800EBBA8 */
void AppoAndDah_CalbaniaPlains_RunLeadStep(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    if (data->frontOfBaseData.calbania.invincibilityTimer != 0) {
        if (--data->frontOfBaseData.calbania.invincibilityTimer != 0) {
            if ((data->frontOfBaseData.calbania.invincibilityTimer & 3) != 0) {
                self->flags |= ENTITY_VISIBLE;
            } else {
                self->flags &= ~ENTITY_VISIBLE;
            }
        } else {
            self->flags |= ENTITY_VISIBLE;
            data->frontOfBaseData.calbania.fallFlags &= ~APPO_AND_DAH_NO_HIT_SPHERE;
        }
    } else if ((data->frontOfBaseData.calbania.fallFlags & APPO_AND_DAH_IGNORES_DAMAGE) == 0 &&
               CheckAppoAndDahHit(self) != 0) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    g_appoAndDahCalbaniaPlainsLeadSteps[self->step](self);
    if (data->frontOfBaseData.calbania.invincibilityTimer != 0) {
        data->frontOfBaseData.calbania.fallFlags |= APPO_AND_DAH_NO_HIT_SPHERE;
    }
    if (AppoAndDah_MoveWithCollision(self) != 0) {
        self->airborne = 1;
        if ((data->frontOfBaseData.calbania.fallFlags & APPO_AND_DAH_NO_FALL) == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((data->frontOfBaseData.calbania.moveEvents &
                (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) != 0 &&
               (data->frontOfBaseData.calbania.fallFlags & APPO_AND_DAH_IGNORES_WALLS) == 0) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        ENTITY_START_STATE(self, 3);
        self->flags |= ENTITY_VISIBLE;
        data->frontOfBaseData.calbania.fallFlags |= APPO_AND_DAH_NO_HIT_SPHERE;
    }
}

/* 0x800EC534 */
void AppoAndDah_CalbaniaPlains_KnockedBack(Actor *self)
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
            data->frontOfBaseData.calbania.fallFlags =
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
            ResetScale(self);
        case 1:
            damage = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading - (int)data->hitHeading);
            if (damage != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->phase++;
                data->frontOfBaseData.calbania.fallFlags &= ~(APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES);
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
                data->frontOfBaseData.calbania.invincibilityTimer = 64;
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                if ((g_randomSeed & 3) != 0) {
                    for (damage = data->frontOfBaseData.calbania.pointCount; damage != 0; damage--) {
                        if (data->routeData.route[damage].x[self->variant] <
                            self->position.components.x.parts.units) {
                            data->frontOfBaseData.calbania.nextRoutePoint = (char)damage;
                            break;
                        }
                    }
                    if (damage == 0) {
                        data->frontOfBaseData.calbania.nextRoutePoint = 1;
                    }
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC2C4 */
void AppoAndDah_CalbaniaPlains_HopAtRouteEnd(Actor *self)
{
    uint32_t landed;
    int distanceXZ;
    uint32_t heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_FALL;
            self->velocity.z = 0;
            self->animation = 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 33;
                self->phase = 2;
                self->airborne = 1;
                self->velocity.y = -512;
                self->acceleration.y = 64;
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_JUMP, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_JUMP, &self->position.coordinates);
                }
            }
            break;
        case 2:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 34;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 32;
                self->phase = 1;
                distanceXZ = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if ((int)distanceXZ < 3072) {
                    ENTITY_START_STATE(self, 0x202);
                } else if (6144 < (int)distanceXZ) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((EntityBody *)self, (uint32_t)heading, 256);
}

/* 0x800EC0E4 */
void AppoAndDah_CalbaniaPlains_HopUntilPlayerFollows(Actor *self)
{
    uint32_t landed;
    int difference;
    int distanceXZ;
    int playerDistance;
    uint32_t heading;
    EntityPosition spot = {0}; /* original stack */

    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_FALL;
            self->velocity.z = 0;
            self->animation = 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->velocity.y = -512;
                self->acceleration.y = 64;
                self->animation = 33;
                self->airborne = 1;
                self->phase = 2;
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_JUMP, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_JUMP, &self->position.coordinates);
                }
            }
            break;
        case 2:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 34;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 32;
                self->phase = 1;
                spot.x.parts.units =
                    data->routeData.route[data->frontOfBaseData.calbania.pointCount].x[self->variant];
                spot.z.parts.units =
                    data->routeData.route[data->frontOfBaseData.calbania.pointCount].z[self->variant];
                playerDistance = GetDistanceXZ(&g_cachedPlayerPosition, &spot);
                distanceXZ = GetDistanceXZ(&self->position.coordinates, &spot);
                difference = playerDistance - distanceXZ;
                if (difference < 3072 || difference > 6144) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
    heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 256);
}

/* 0x800ECAF0 */
void AppoAndDah_CalbaniaPlains_StandAtEndSpot(Actor *self)
{
    uint32_t heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    if (self->phase == 0) {
        data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_STICKS_TO_FLOOR;
        ENTITY_START_PHASE(self, 1);
        self->airborne = 0;
        self->animation = 0;
        self->position.components.x.parts.units =
            data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].x[self->variant];
        self->position.components.z.parts.units =
            data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].z[self->variant];
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->position.components.y.parts.units = -320;
    } else {
        self->position.components.y.parts.units = -544;
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 256);
}
