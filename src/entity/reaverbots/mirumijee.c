#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "mirumijee_carrying.h"
#include "mirumijee_matrix_battery.h"
#include "mirumijee_random.h"
#include "mirumijee_steps.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F6734 */
void Mirumijee_KnockedIntoAir(Actor *self)
{
    uint8_t flags;
    int landed;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->status = 0x42;
            self->animation = 3;
            self->rotation.heading = data->turnSpeed;
            self->airborne = 1;
            self->velocity.x = 0;
            self->velocity.z = -500;
            self->velocity.y = -800;
            self->acceleration.y = 100;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            if (self->life < 0) {
                flags = data->status | MIRUMIJEE_NO_FALL;
            } else {
                flags = data->status & ~MIRUMIJEE_NO_FALL;
            }
            data->status = flags;
        case 1:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 4;
                self->phase++;
                data->extra.timer = 2;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->velocity.z = -480;
                self->velocity.y = -512;
                self->phase++;
                self->acceleration.y = 102;
                return;
            }
            break;
        case 3:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5C34 */
void Mirumijee_RunStep(Actor *self)
{
    uint32_t result;
    MirumijeeData *data = (MirumijeeData *)&self->data;
    self->tint = ENTITY_TINT_NORMAL;
    if (self->entityCollision != 0) {
        Mirumijee_ReactToWallHit(self);
    }
    if ((((signed char)self->wasOnEntity != 0) && (self->onEntity == 0)) && ((data->status & MIRUMIJEE_NO_FALL) == 0)) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    g_mirumijeeSteps[self->step](self);
    if ((data->status & MIRUMIJEE_IGNORES_HITS) == 0) {
        Mirumijee_TakeDamage(self);
    }
    if (self->life < 0) {
        return;
    }
    result = Mirumijee_MoveWithCollision(self);
    if (result != 0 && (data->status & MIRUMIJEE_NO_FALL) == 0) {
        self->step = 6;
        self->airborne = 1;
        ENTITY_RESET_PHASE(self);
    } else if (result == 0 && (data->contact & (MIRUMIJEE_CONTACT_WALL_X | MIRUMIJEE_CONTACT_WALL_Z)) != 0 &&
               (data->status & MIRUMIJEE_IGNORES_WALLS) == 0) {
        if (self->airborne == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else {
            ReflectAnglesOnCollision(&self->rotation, 0);
            self->step = 9;
            ENTITY_RESET_PHASE(self);
        }
    }
    result = TryPlayerLiftEntity(self, 0);
    if (result != 0) {
        ENTITY_START_STATE(self, 3);
        data->status |= MIRUMIJEE_LIFTED;
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F6290 */
void Mirumijee_PounceAtPlayer(Actor *self)
{
    int landed;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x40;
            self->animation = 5;
            ENTITY_START_PHASE(self, 1);
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = 80;
            self->acceleration.z = 0;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.z = 0;
                self->animation = 6;
                data->extra.timer = 10;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            return;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 7;
                self->airborne = 1;
                MoveEntityLocal((struct EntityBody *)self, 0, -1440, -1600);
                PlaySoundAt(SOUND_MIRUMIJEE_JUMP, &self->position.coordinates);
                return;
            }
            break;
        case 3:
            ENTITY_START_PHASE(self, 4);
            self->velocity.y = -213;
            self->acceleration.y = 71;
            self->velocity.z = -880;
            data->status |= MIRUMIJEE_ATTACKING | MIRUMIJEE_BOUNCES;
        case 4:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                ENTITY_START_PHASE(self, 5);
                self->animation = 8;
                self->airborne = 0;
                self->velocity.y = 0;
                self->acceleration.y = 0;
                data->status &= ~MIRUMIJEE_ATTACKING;
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -160);
    }
}

/* 0x800F6B24 */
void Mirumijee_FallAfterThrow(Actor *self)
{
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    uint32_t landed;
    if ((data->hit.flags & HIT_BODY) != 0) {
        if (0 <= self->life) {
            self->velocity.z = (short)(-(int)self->velocity.z >> 1);
            self->life = 65535;
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units - 64,
                                     self->position.components.z.parts.units);
            data->status |= MIRUMIJEE_LIFTED;
        }
    } else if (self->entityCollision != 0) {
        Mirumijee_ReactToWallHit(self);
        self->life = 65535;
    }
    landed = Mirumijee_FallAndBounce(self, (int)data->fallHeading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            self->animation = 17;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->status &= ~MIRUMIJEE_THROWN;
        } else {
            if (self->life >= 0) {
                ENTITY_START_STATE(self, 2);
            } else {
                ENTITY_START_STATE(self, 4);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Mirumijee_MoveWithCollision(self);
    if ((data->contact & (MIRUMIJEE_CONTACT_WALL_X | MIRUMIJEE_CONTACT_WALL_Z)) != 0) {
        self->animation = 3;
        data->fallHeading = self->rotation.heading;
        self->velocity.z = -240;
        self->velocity.y = -480;
        self->velocity.x = 0;
        self->acceleration.y = 120;
    }
}

/* 0x800F5F18 */
void Mirumijee_WalkInCurve(Actor *self)
{
    int step;
    int turnSpeed;
    MirumijeeData *data = (MirumijeeData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
        ACTOR_DATA(self)->velocity.xy = 0;
        self->velocity.z = -80;
        self->acceleration.z = 0;
        step = self->step;
        turnSpeed = (rand() & 0x1ff) + 512;
        turnSpeed = turnSpeed / 30;
        if (step == 2) {
            turnSpeed = -turnSpeed;
        }
        data->turnSpeed = turnSpeed;
    }
    self->rotation.heading += data->turnSpeed;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    PickMirumijeeRandomState(self);
}

/* 0x800F6EF8 */
uint32_t Mirumijee_TakeDamage(Actor *self)
{
    uint32_t hit;
    signed char hitsLeft;
    int damageTaken;
    int died;
    int damage;
    MirumijeeData *data = (MirumijeeData *)&self->data;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((hit & HIT_DAMAGE) != 0) {
        damageTaken = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->turnSpeed = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            hitsLeft = data->hitsLeft - 1;
            data->hitsLeft = hitsLeft;
            if (hitsLeft <= 0) {
                data->hitsLeft = 2;
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
            if (self->airborne != 0) {
                self->step = 11;
            } else {
                self->step = 10;
            }
            ENTITY_RESET_PHASE(self);
            damageTaken = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            ENTITY_RESET_PHASE(self);
            self->tint = ENTITY_TINT_FLASH;
            data->turnSpeed = data->hitHeading;
            if (((hit & 0x4000000) == 0) && (self->airborne == 0)) {
                if ((hit & 0x2000000) != 0) {
                    self->step = 12;
                }
            } else {
                self->step = 11;
            }
            damageTaken = damage;
        }
        died = AddEntityLife(self, -damageTaken);
        if (died != 0) {
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F7020 */
uint32_t Mirumijee_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= MIRUMIJEE_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= MIRUMIJEE_CONTACT_WALL_Z;
        }
        if ((data->status & MIRUMIJEE_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= MIRUMIJEE_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= MIRUMIJEE_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if ((self->airborne == 0) && (self->onEntity == 0)) {
        if (16 < result - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->status & MIRUMIJEE_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800F5E1C */
void PickMirumijeeRandomState(Actor *self)
{
    signed char stateTimer;
    uint8_t nextStep;
    int coinFlip;
    uint32_t roll;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    stateTimer = --data->stateTimer;
    if (stateTimer == -1) {
        data->stateTimer = 30;
        roll = rand();
        nextStep = g_mirumijeeRandomSteps[roll & 0xf];
        self->step = nextStep;
        ENTITY_RESET_PHASE(self);
        coinFlip = rand();
        data->turnDirectionData.turnDirection = (uint16_t)coinFlip & 1;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F6C8C */
uint32_t Mirumijee_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((MIRUMIJEE_DATA(self)->contact & 4) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800F5DCC */
void Mirumijee_Idle(Actor *self)
{
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    data->status = 0;
    if (self->phase == 0) {
        self->phase++;
        self->animation = 0;
        ACTOR_DATA(self)->velocity.xy = 0;
        ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
        data->stateTimer = 5;
    }
    PickMirumijeeRandomState(self);
}

/* 0x800F66B0 */
void Mirumijee_FallOffEdge(Actor *self)
{
    int landed;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4c;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
        case 1:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F68A4 */
void Mirumijee_SlideBackFromHit(Actor *self)
{
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 4;
        self->velocity.x = 0;
        self->velocity.z = -384;
        self->acceleration.z = 64;
        if ((signed char)self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)data->turnSpeed, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    self->velocity.z += self->acceleration.z;
    if (0 <= self->velocity.z) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life < 0) {
        ENTITY_START_STATE(self, 4);
    }
}

/* 0x800F6560 */
void Mirumijee_BounceOffWall(Actor *self)
{
    uint8_t flags;
    int landed;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->status = 0x48;
            self->animation = 3;
            self->airborne = 1;
            self->velocity.x = 0;
            self->velocity.z = -240;
            self->velocity.y = -480;
            self->acceleration.y = 120;
            if (self->life < 0) {
                flags = data->status | MIRUMIJEE_NO_FALL;
            } else {
                flags = data->status & ~MIRUMIJEE_NO_FALL;
            }
            data->status = flags;
        case 1:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 4;
                self->phase++;
                data->extra.timer = 2;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->velocity.z = -213;
                self->velocity.y = -320;
                self->phase++;
                self->acceleration.y = 106;
                return;
            }
            break;
        case 3:
            landed = Mirumijee_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5FEC */
void Mirumijee_LookAround(Actor *self)
{
    uint32_t random;
    int32_t headingDiff;
    uint32_t playerHeading;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 5;
            ENTITY_START_PHASE(self, 1);
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            data->extra.timer = 12;
            random = rand();
            data->turnSpeed = (uint16_t)random & 1;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                data->extra.timer = 15;
                ENTITY_START_PHASE(self, 2);
                self->animation = (signed char)data->turnSpeed + 9;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                data->extra.timer = 20;
                ENTITY_START_PHASE(self, 3);
                self->animation = (signed char)data->turnSpeed + 11;
                return;
            }
            break;
        case 3:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 4);
                self->animation = (signed char)data->turnSpeed + 13;
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                headingDiff = (int)playerHeading - (uint32_t)self->rotation.heading & ANGLE_MASK;
                if ((ANGLE_135 < headingDiff) && (headingDiff < ANGLE_225)) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F71E0 */
uint32_t Mirumijee_ReactToWallHit(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint32_t collision;
    int reflected;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 0x23;
        }
        if ((data->status & MIRUMIJEE_BOUNCES) != 0) {
            reflected = ReflectAnglesOnCollision(&self->rotation, collision);
            if (reflected != 0) {
                data->contact |= 4;
            }
        }
    }
    if ((signed char)self->onEntity != 0) {
        data->contact |= 0x10;
    }
    return 0;
}

/* 0x800F6448 */
void Mirumijee_TurnAwayFromWall(Actor *self)
{
    short turnSpeed;
    int turnDirection;
    int random;
    MirumijeeData *data = (MirumijeeData *)&self->data;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 4;
        turnDirection = self->rotation.heading - self->previousRotation.heading;
        random = rand();
        turnSpeed = g_mirumijeeTurnSpeeds[random & 0xf];
        data->turnSpeed = turnSpeed;
        if (turnDirection != 0) {
            if (turnDirection < 0) {
                data->turnSpeed = -turnSpeed;
            }
        } else if ((data->turnDirectionData.turnDirection & 1) != 0) {
            data->turnSpeed = -turnSpeed;
        }
        self->velocity.z = -80;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    self->rotation.heading += data->turnSpeed;
    if ((data->contact & (MIRUMIJEE_CONTACT_WALL_X | MIRUMIJEE_CONTACT_WALL_Z)) == 0) {
        if (self->rotation.heading < ANGLE_180) {
            self->step = 2;
        } else {
            self->step = 3;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE554 */
void Mirumijee_Despawn(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    RemoveActor(self);
}

/* 0x800F6174 */
void Mirumijee_ChasePlayer(Actor *self)
{
    int32_t headingDiff;
    uint32_t playerHeading;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->animation = 2;
        ACTOR_DATA(self)->velocity.xy = 0;
        self->velocity.z = -256;
        self->acceleration.z = 0;
        data->extra.timer = 90;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, playerHeading, 68);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    playerHeading -= self->rotation.heading;
    headingDiff = playerHeading & ANGLE_MASK;
    if ((headingDiff <= 256 || 3840 <= headingDiff) &&
        (uint32_t)GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 300) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        return;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F5678 */
void UpdateMirumijee(Actor *self)
{
    MirumijeeData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = MIRUMIJEE_DATA(self);
    g_mirumijeeStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        EntityStats *stats;
        int hitState;
        int variantFlag;
        int noLockOn;
        int damage;
        void *partPosition;
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        stats = &g_entityStats[self->type][self->statsRow];
        hitState = (signed char)data->status;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if (!(hitState & MIRUMIJEE_LIFTED)) {
            variantFlag = 0;
            if (self->statsRow != 0) {
                variantFlag = 0x8000;
            }
            if (!(hitState & MIRUMIJEE_THROWN)) {
                noLockOn = ((hitState & MIRUMIJEE_NO_LOCK_ON) != 0) << 19;
                if (!(hitState & MIRUMIJEE_ATTACKING)) {
                    damage = stats->contactDamage;
                    partPosition = GetModelPartPosition(self, 0);
                    AddHitSphere(partPosition, &data->hit,
                                 (uint32_t)self->index << 24 | ((noLockOn | 0x500000) & 0x00ffffffu) |
                                     ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x0001ffffu) |
                                     stats->stunDamage >> 2,
                                 variantFlag | ((damage | HIT_BODY) & 0x00ffffffu));
                } else {
                    damage = stats->attackDamage;
                    partPosition = GetModelPartPosition(self, 1);
                    AddHitSphere(partPosition, &data->hit,
                                 (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                     ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x0001ffffu) |
                                     stats->hitRadiusData.hitRadius >> 2,
                                 variantFlag | ((damage | HIT_BODY) & 0x00ffffffu));
                }
            } else {
                partPosition = GetModelPartPosition(self, 0);
                damage = stats->shotDamage;
                AddHitSphere(
                    partPosition, &data->hit,
                    (uint32_t)self->index << 24 |
                        ((stats->reputationCost >> 2 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200000)) & 0x00ffffffu),
                    variantFlag | ((damage | HIT_FROM_PLAYER) & 0x00ffffffu));
            }
        }
        if (*(uint16_t *)&self->state != 3) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
        QueueCollisionBody(self);
    }
}

extern ActorFunc g_mirumijeeLiftedSteps[];

/* 0x800F6980 */
void Mirumijee_RunLiftedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_mirumijeeLiftedSteps, step)(self);
}

/* 0x800F5928 */
void Mirumijee_Init(Actor *self)
{
    uint32_t result;
    int life;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    result = AttachEntityModelVariant(self, &self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_mirumijeeCollisionShape;
    self->extraCollisionShapes = g_mirumijeeExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hitsLeft = 2;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 0);
}

/* 0x800F69BC */
void Mirumijee_Carried(Actor *self)
{
    int release;
    LongVector throwVelocity;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 15;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~MIRUMIJEE_LIFTED;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
        data->turnSpeed = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -512, -896);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            self->animation = 16;
            data->fallHeading = data->turnSpeed;
            release = g_mirumijeeThrowTurns[rand() & 3];
            data->turnSpeed += release;
            data->status |= MIRUMIJEE_THROWN;
        } else {
            self->velocity.y = -480;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnSpeed;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Mirumijee_FallAfterThrow(self);
    }
}

/* 0x800F6D1C */
void Mirumijee_Explode(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    short timer;
    EntityStats *stats;
    Model *explosion;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        data->extra.timer = 20;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 0;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0) {
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Mirumijee_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F5A28 */
void Mirumijee_WaitToActivate(Actor *self)
{
    int kind;
    int floorHeight;
    int result;
    uint32_t areaSignal;
    int signalId;
    ResidualVector jump;
    int distance;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        kind = self->variant;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
        self->tint = ENTITY_TINT_NORMAL;
        switch (kind) {
            case 0:
                data->extra.timer = 1;
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = (uint16_t)floorHeight;
                break;
            case 1:
                data->extra.timer = 1;
                break;
            case 2:
                result = rand();
                data->extra.timer = ((uint16_t)result & 0xf) + 1;
                result = rand() & 0xfff;
                distance = (rand() & 0x1ff) << 4;
                jump = MakeHeadingVectorXZ(result, distance);
                MoveEntityLocal((struct EntityBody *)self, jump.x, jump.y, jump.z);
                break;
        }
    }
    Mirumijee_MoveWithCollision(self);
    switch (self->variant) {
        case 2:
            if ((data->contact & (MIRUMIJEE_CONTACT_WALL_X | MIRUMIJEE_CONTACT_WALL_Z)) != 0) {
                ENTITY_START_STATE(self, 5);
            }
        case 0:
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                signalId = FindAreaSignalForEntity(self, 3);
                areaSignal = ReadAreaSignal(signalId, 0);
                if (areaSignal != 0) {
                    self->subPhase++;
                    result = rand();
                    data->extra.timer = ((uint16_t)result & 7) + 1;
                    return;
                }
                result = IsOffScreenAndFar(&self->position.coordinates, 0);
                if (result == 0) {
                    ENTITY_START_STATE(self, 2);
                    RaiseAreaSignal(signalId, 1);
                    return;
                }
            } else {
                data->extra.timer--;
                if (data->extra.timer == 0) {
                    ENTITY_START_STATE(self, 2);
                }
            }
    }
}

/* 0x800F5EA8 */
void Mirumijee_WalkForward(Actor *self)
{
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    self->velocity.z = -80;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.z = 0;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    PickMirumijeeRandomState(self);
}
