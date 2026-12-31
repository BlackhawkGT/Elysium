#include "angles.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "carryable_actor_data.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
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
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_resource_table_flags.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "servbot_carried_callbacks.h"
#include "servbot_common_callbacks.h"
#include "servbot_common_collision.h"
#include "servbot_helpers.h"
#include "servbot_shooter_steps.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

CollisionShape g_servbotShooterCollisionShape = { -24, 24, -96, 0, -24, 24 };

extern ActorFunc g_servbotShooterStates[];

extern ActorFunc g_servbotShooterChargePhases[];

extern ActorFunc g_servbotShooterCarriedPhases[];

extern ActorFunc g_servbotCommonCarriedSteps[];

/* 0x800EB4F0 */
void Servbot_BounceAfterThrow(Actor *self)
{
    int landed;
    CarryableActorData *data = PIG_DATA(self);
    if ((data->parentData.shooter.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
    }
    landed = Servbot_Shooter_Bounce(self, self->rotation.heading);
    if (landed != 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        data->shooterFlagsData.shooter.shooterPhase = 2;
        data->shooterFlagsData.shooter.shooterFlags =
            (data->shooterFlagsData.shooter.shooterFlags | 0xc) & ~SERVBOT_SHOOTER_NO_SHADOW;
    }
    Servbot_Shooter_MoveWithCollision(self);
}

/* 0x800ECF34 */
uint32_t FallAndBounceOnGround(Actor *self, uint32_t heading)
{
    if ((PIG_DATA(self)->timerData.contactAndTurn.contact & 2) != 0) {
        PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    if ((PIG_DATA(self)->timerData.contactAndTurn.contact & 1) != 0) {
        PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EBB98 */
void Servbot_TurnTowardPlayer(Actor *self)
{
    short sideAngle;
    int turn;
    sideAngle = (signed char)self->spawn.settings.spawnSetting != 0 ? 128 : -128;
    turn = ShortestAngleDelta12(
        self->rotation.heading,
        ((short)GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + (short)sideAngle) &
            ANGLE_MASK);
    if (turn >= 64) {
        self->rotation.heading += 64;
        return;
    }
    if (turn <= -64) {
        self->rotation.heading -= 64;
        return;
    }
    self->rotation.heading += (short)turn;
}

/* 0x800EBC48 */
int GetActorDistanceToPointXZ(Actor *self, EntityPosition *point)
{
    int distance;
    EntityPosition levelPoint = {0}; /* original stack */

    levelPoint.x.parts.units = point->x.parts.units;
    levelPoint.y.parts.units = self->position.components.y.parts.units;
    levelPoint.z.parts.units = point->z.parts.units;
    distance = GetDistanceXZ(&self->position.coordinates, &levelPoint);
    return distance;
}

/* 0x800EBA60 */
void Servbot_AlignHeadingWithPart(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    PaddedShortVector partPoint;
    ShortVector spot;
    EntityPosition target;
    partPoint.x = g_servbotHomeSides[(signed char)self->spawn.settings.spawnSetting].x;
    partPoint.y = 0;
    partPoint.z = g_servbotHomeSides[(signed char)self->spawn.settings.spawnSetting].z;
    TransformPointByModelPart(PIG_DATA(self)->parentData.shooter.parent, 1, &partPoint, &spot);
    target.x.value = (uint32_t)spot.x << 16;
    target.y.value = self->position.components.y.value;
    target.z.value = (uint32_t)spot.z << 16;
    self->rotation.heading +=
        ShortestAngleDelta12(self->rotation.heading, (int16_t)GetHeadingTo(&target, &self->position.coordinates));
}

/* 0x800EB79C */
int Servbot_TakeDamageAndPickFall(Actor *self)
{
    int hitHeading;
    CarryableActorData *data = PIG_DATA(self);
    uint32_t hit = data->parentData.shooter.hit.flags;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(hit & HIT_DAMAGE)) != 0) {
            data->headingData.heading = (short)data->parentData.shooter.hitDirection;
            hitHeading = data->headingData.heading;
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, hitHeading) + ANGLE_90) < ANGLE_180) {
                self->step = 6;
            } else {
                self->step = 7;
            }
            ENTITY_RESET_PHASE(self);
            data->shooterFlagsData.shooter.shooterPhase = 2;
            data->shooterFlagsData.shooter.shooterFlags |= SERVBOT_SHOOTER_KNOCKED_DOWN;
            PlaySoundAt((signed char)self->spawn.settings.spawnSetting + 0x220, &self->position.coordinates);
            return -1;
        }
        data->headingData.heading = (short)data->parentData.shooter.hitDirection;
    }
    return 0;
}

/* 0x800EB684 */
void Servbot_UpdateHitSpheres(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    EntityStats *stats;
    short damage;
    uint8_t strength;
    uint32_t hitClass;
    uint32_t hitKind;
    uint32_t bit31Flag;
    uint32_t sphereFlags;
    short center[3];

    data->parentData.shooter.hit.x = self->previousPosition.x.parts.units;
    data->parentData.shooter.hit.z = self->previousPosition.z.parts.units;
    data->parentData.shooter.hit.flags = 0;
    stats = g_entityStats[self->type] + self->variant;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    if (data->shooterFlagsData.shooter.shooterPhase == 1) {
        damage = stats->contactDamage;
        hitClass = HIT_CLASS_ENEMY;
        hitKind = HIT_BODY | HIT_KNOCKDOWN;
        bit31Flag = 0x80000000;
        sphereFlags = HIT_COMPARE_STRENGTH;
        strength = stats->hitStrength;
        center[1] -= 48;
    } else if (data->shooterFlagsData.shooter.shooterPhase == 2) {
        damage = stats->contactDamage;
        hitClass = HIT_CLASS_ENEMY;
        hitKind = HIT_BODY;
        bit31Flag = 0;
        sphereFlags = HIT_NO_LOCK_ON;
        strength = stats->hitStrength;
    } else if (data->shooterFlagsData.shooter.shooterPhase != 3) {
        return;
    } else {
        hitClass = 0x200000;
        hitKind = HIT_FROM_PLAYER;
        bit31Flag = 0x80000000;
        damage = stats->shotDamage;
        sphereFlags = HIT_NO_LOCK_ON;
        strength = 0;
    }
    AddHitSphere(center, &data->parentData.shooter.hit,
                 ((uint32_t)self->index << 24 | hitClass | sphereFlags) |
                     (((uint32_t)strength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x0001ffffu) | 0xc,
                 damage | (bit31Flag | hitKind));
}

/* 0x800ECDCC */
void Servbot_Common_FallAfterThrow(Actor *self)
{
    uint32_t landed;
    EntityStats *stats;
    CarryableActorData *data = PIG_DATA(self);
    stats = g_entityStats[self->type];
    if ((PIG_DATA(self)->parentData.collision.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        data->moodData.behavior.landed = 1;
        if (0 <= self->life) {
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            self->life = -1;
            data->animationStartFrameData.animation.animationStartFrame |= SERVBOT_COMMON_NO_HIT_SPHERE;
        }
    }
    landed = FallAndBounceOnGround(self, self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (0 <= self->life) {
                if (AddEntityLife(self, -(int)stats->hitRadiusData.hitReputationCost) != 0) {
                    AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                             self->position.components.y.parts.units,
                                             self->position.components.z.parts.units);
                }
            }
            self->subPhase++;
        } else {
            ENTITY_START_STATE(self, 1);
            self->step = 3;
            self->airborne = 0;
            data->animationStartFrameData.animation.animationStartFrame &= 0xf7;
        }
    }
    Servbot_Common_MoveWithCollision(self);
}

/* 0x800EB3EC */
void Servbot_Common_Carried(Actor *self)
{
    int release;
    LongVector throwVector;
    CarryableActorData *data = PIG_DATA(self);
    Player *player = &g_player;

    data->timerData.contactAndTurn.contact = 0;
    if (self->phase == 0) {
        self->phase = 1;
        if (self->life >= 0) {
            self->animation = 13;
            SetEyesFrame(self, 6);
        } else {
            self->animation = 14;
            SetEyesFrame(self, 6);
        }
        data->moodData.behavior.landed = 0;
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVector, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVector.y;
            self->velocity.z = (short)throwVector.z;
            data->animationStartFrameData.animation.animationStartFrame = 30;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->animationStartFrameData.animation.animationStartFrame = 15;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        data->moodData.behavior.mood = 0;
        SetEyesFrame(self, 6);
        self->animation = 16;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Servbot_Common_FallAfterThrow(self);
    }
}

/* 0x800EC948 */
void Servbot_Common_WatchThenHop(Actor *self)
{
    g_servbotCommonWatchThenHopPhases[(uint32_t)self->phase](self);
    PIG_DATA(self)->moodData.behavior.offScreenTimer = 90;
}

/* 0x800ECAFC */
void Servbot_Common_HopUp(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    switch (self->subPhase) {
        case 0:
            self->animation = 20;
            self->velocity.z = 0;
            self->acceleration.y = 64;
            if (data->headingData.heading == 0) {
                self->velocity.y = -384;
                SetEyesFrame(self, 0);
            } else {
                self->velocity.y = -640;
                SetEyesFrame(self, 6);
            }
            data->animationStartFrameData.animation.animationStartFrame = 40;
            data->moodData.behavior.mood = 0;
            data->moodData.behavior.startled = 0;
            self->subPhase = 1;
            return;
        case 1:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 21;
                self->subPhase = 2;
                self->airborne = 1;
                return;
            }
            break;
        case 2:
            if (FallAndBounceOnGround(self, self->rotation.heading)) {
                self->subPhase = 3;
                self->airborne = 0;
                self->animation = 22;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if (data->headingData.heading != 0) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                } else {
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
}

/* 0x800EC61C */
void Servbot_Common_HopBackward(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->animation = 21;
            self->velocity.x = 0;
            self->velocity.y = -384;
            self->velocity.z = -128;
            self->airborne = 1;
            SetEyesFrame(self, 0);
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moodData.behavior.mood = 0;
            data->moodData.behavior.startled = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 64;
            if (self->airborne == 0) {
                random = NEXT_RANDOM2();
                if (!((0 <= (int)(0x24249048U << (random & 0x1f))) && (0 <= self->life))) {
                    self->animation = 23;
                    ENTITY_START_PHASE(self, 3);
                    SetEyesFrame(self, 6);
                } else {
                    self->animation = 22;
                    ENTITY_START_PHASE(self, 2);
                    data->moodData.behavior.mood = 2;
                }
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (0 > self->life) {
                    self->step = 10;
                    ENTITY_RESET_PHASE(self);
                } else {
                    data->moveHeadingData.stateTimer = (short)(signed char)g_servbotDazedTimes[NEXT_RANDOM2() & 0xf];
                    ENTITY_START_PHASE(self, 4);
                }
                return;
            }
            break;
        case 4:
            data->moveHeadingData.stateTimer--;
            if (data->moveHeadingData.stateTimer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC0BC */
void Servbot_Common_GetUpFromBack(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    if (self->phase == 0) {
        self->animation = 7;
        data->animationStartFrameData.animation.animationStartFrame = 0;
        data->moodData.behavior.mood = 2;
        self->phase = 1;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC2D8 */
void Servbot_Common_GetUpFromFront(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    if (self->phase == 0) {
        self->animation = 11;
        data->animationStartFrameData.animation.animationStartFrame = 0;
        data->moodData.behavior.mood = 2;
        self->phase = 1;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC8B0 */
void Servbot_Common_BounceAndLand(Actor *self)
{
    int landed;
    CarryableActorData *data = PIG_DATA(self);
    landed = FallAndBounceOnGround(self, self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->subPhase = 1;
            return;
        }
        self->airborne = 0;
        data->animationStartFrameData.animation.animationStartFrame &= 0xf7;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC82C */
void Servbot_Common_FallAfterBump(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    if (self->phase == 0) {
        self->animation = 16;
        SetEyesFrame(self, 6);
        data->moodData.behavior.mood = 0;
        data->animationStartFrameData.animation.animationStartFrame |= 8;
        self->velocity.y = 64;
        self->acceleration.y = 64;
        self->velocity.z = 0;
        self->airborne = 1;
        data->moodData.behavior.startled = 0;
        ENTITY_START_PHASE(self, 1);
    }
    Servbot_Common_BounceAndLand(self);
}

/* 0x800EBACC */
void Servbot_Common_ChooseWalkOrStartle(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    data->animationStartFrameData.animation.animationStartFrame = 0;
    data->moodData.behavior.mood = 1;
    ENTITY_RESET_PHASE(self);
    if (((int)(0x14a000U << (NEXT_RANDOM2() & 0x1f)) < 0) && (data->moodData.behavior.startled == 0)) {
        self->step = 3;
        Servbot_Common_Startle(self);
        return;
    }
    data->timerData.contactAndTurn.turnSide = (uint8_t)(0xaaaaaaaa >> (NEXT_RANDOM2() & 0x1f)) & 1;
    self->step = 2;
    Servbot_Common_WalkAround(self);
}

/* 0x800EBF10 */
void Servbot_Common_FallBackward(Actor *self)
{
    uint32_t landed;
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            data->animationStartFrameData.animation.animationStartFrame = 14;
            data->moodData.behavior.mood = 0;
            self->velocity.y = -384;
            self->velocity.z = -384;
            self->acceleration.y = 64;
            self->rotation.heading = data->headingData.heading;
            self->airborne = 1;
            data->moodData.behavior.startled = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = FallAndBounceOnGround(self, self->rotation.heading);
            if (landed != 0) {
                self->animation = 6;
                PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
                data->animationStartFrameData.animation.animationStartFrame &= 0xf1;
                self->airborne = 0;
                data->moodData.behavior.mood = 2;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                data->moveHeadingData.stateTimer = (short)(signed char)g_servbotLyingTimes[NEXT_RANDOM2() & 0xf];
                return;
            }
            break;
        case 3:
            data->moveHeadingData.stateTimer--;
            if (data->moveHeadingData.stateTimer == 0) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (self->life < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ECFF4 */
uint32_t Servbot_Common_MoveWithCollision(Actor *self)
{
    uint32_t collision;
    int floorY;
    uint32_t moveResult;
    CarryableActorData *data = PIG_DATA(self);

    moveResult = 0;
    data->timerData.contactAndTurn.contact = 0;
    collision = TestEntityMapCollision(self);
    if ((collision & COLLISION_OFF_MAP) != 0) {
        data->timerData.contactAndTurn.contact |= 8;
    }
    if ((int)collision < 0) {
        moveResult = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)moveResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & COLLISION_WALL) != 0) {
            data->timerData.contactAndTurn.contact = 1;
        }
        if ((data->animationStartFrameData.animation.animationStartFrame & 8) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, moveResult);
            if (floorY != 0) {
                data->timerData.contactAndTurn.contact |= 2;
            }
        }
    }
    floorY = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < floorY - self->position.components.y.parts.units) {
            data->timerData.contactAndTurn.contact |= 4;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorY;
        return 0;
    }
    if (((data->animationStartFrameData.animation.animationStartFrame & 8) == 0) &&
        ((moveResult & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->timerData.contactAndTurn.contact |= 2;
    }
    return 0;
}

/* 0x800EC51C */
void Servbot_Common_SpawnRisingSmokeRandomly(Actor *self)
{
    Model *spawned;
    CarryableActorData *data = PIG_DATA(self);
    data->animationStartFrameData.animation.animationStartFrame = 8;
    data->moodData.behavior.mood = 2;
    if (((g_frameCounter & 7) == 0) && data->moodData.behavior.offScreenTimer == 90 &&
        (int32_t)(0x15c200u << (NEXT_RANDOM2() & 0x1f)) < 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = ENTITY_ACTIVE;
            spawned->type = 3;
            spawned->variant = 6;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.value = self->position.components.x.value;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units - 32;
            spawned->position.components.z.value = self->position.components.z.value;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 1;
        }
    }
}

/* 0x800EB3F4 */
void UpdateServbot_Common(Actor *self)
{
    CarryableActorData *data;
    EntityStats *stats;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    data = PIG_DATA(self);
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    g_servbotCommonStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            data->parentData.collision.hit.x = self->previousPosition.x.parts.units;
            data->parentData.collision.hit.z = self->previousPosition.z.parts.units;
            data->parentData.collision.hit.flags = 0;
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
            data->parentData.collision.hit.x = self->previousPosition.x.parts.units;
            data->parentData.collision.hit.z = self->previousPosition.z.parts.units;
            data->parentData.collision.hit.flags = 0;
        }
        if ((data->animationStartFrameData.animation.animationStartFrame & SERVBOT_COMMON_NO_HIT_SPHERE) == 0) {
            stats = g_entityStats[self->type];
            if ((data->animationStartFrameData.animation.animationStartFrame & SERVBOT_COMMON_HURTS_ON_TOUCH) == 0) {
                AddHitSphere(
                    &GetModelPartPosition(self, 0)->x, &data->parentData.collision.hit,
                    (uint32_t)self->index << 24 |
                        (((uint32_t)stats->hitStrength << 9 |
                          (HIT_COMPARE_STRENGTH | HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY)) &
                         0x00ffffffu) |
                        8,
                    HIT_BODY);
            } else if (data->moodData.behavior.landed == 0) {
                AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->parentData.collision.hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x20000c),
                             stats->stunDamage | HIT_FROM_PLAYER);
            } else {
                AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->parentData.collision.hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x20000c),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
    if (data->timerData.contactAndTurn.contact & 8) {
        if ((self->variant & 0x7f) == 3) {
            *self->spawn.removedFlag = 1;
        }
        RemoveActor(self);
    }
}

/* 0x800ECC4C */
void Servbot_Common_RunCarriedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_servbotCommonCarriedSteps, step)(self);
}

/* 0x800EB8B8 */
int Servbot_Common_ApplyDamage(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    CarryableActorData *deadData = PIG_DATA(self);
    uint32_t damage;

    if (self->life >= 0) {
        damage = data->parentData.collision.hit.flags & HIT_DAMAGE;
        if (damage != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            data->headingData.heading = data->parentData.second.hit.x;
            if (AddEntityLife(self, -damage) != 0) {
                return 2;
            }
            return 1;
        }
    } else {
        damage = deadData->parentData.collision.hit.flags & HIT_DAMAGE;
        if (damage != 0) {
            deadData->headingData.heading = deadData->parentData.second.hit.x;
            if ((deadData->parentData.collision.hit.flags & HIT_STRENGTH_RESULT) != 0) {
                if ((deadData->parentData.collision.hitDirection & 0xffff0000) != 0) {
                    PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                    return 4;
                }
            } else {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x800EB878 */
void Servbot_Common_RunStep(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    int damageResult;
    if ((data->animationStartFrameData.animation.animationStartFrame & 2) == 0) {
        damageResult = Servbot_Common_ApplyDamage(self);
        if ((data->animationStartFrameData.animation.animationStartFrame & 4) == 0) {
            switch (damageResult) {
                case 1:
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, data->headingData.heading) + ANGLE_90) <
                        ANGLE_180) {
                        self->step = 4;
                    } else {
                        self->step = 6;
                    }
                    ENTITY_RESET_PHASE(self);
                    break;
                case 2:
                    self->step = 8;
                    ENTITY_RESET_PHASE(self);
                    break;
                case 4:
                    self->step = 9;
                    ENTITY_RESET_PHASE(self);
                    break;
            }
        }
    }
    g_servbotCommonSteps[self->step](self);
    if (Servbot_Common_MoveWithCollision(self) != 0) {
        switch (data->moodData.behavior.mood) {
            case 1:
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                break;
        }
    }
    if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
        if (--data->moodData.behavior.offScreenTimer < 0) {
            if ((self->variant & 0x7f) == 3) {
                *self->spawn.removedFlag = 1;
            }
            RemoveActor(self);
        }
    } else {
        data->moodData.behavior.offScreenTimer = 90;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            PIG_DATA(self)->animationStartFrameData.animation.animationStartFrame |= SERVBOT_COMMON_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800EBA54 */
void Servbot_Common_DropIn(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    if (self->phase == 0) {
        self->animation = 16;
        SetEyesFrame(self, 6);
        data->moodData.behavior.mood = 0;
        data->animationStartFrameData.animation.animationStartFrame |= 8;
        self->acceleration.y = 64;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    Servbot_Common_BounceAndLand(self);
}

/* 0x800EC994 */
void Servbot_Common_WatchPlayer(Actor *self)
{
    EntityPosition *position;
    int turn;
    int turning;
    int offScreen;
    uint32_t heading;
    int distance3D;
    CarryableActorData *data = PIG_DATA(self);
    Player *player = &g_player;
    if (self->subPhase == 0) {
        self->animation = 0;
        ACTOR_DATA(self)->velocity.xy = 0;
        ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
        SetEyesFrame(self, 0);
        data->animationStartFrameData.animation.animationStartFrame = 32;
        data->moodData.behavior.mood = 1;
        data->moodData.behavior.startled = 0;
        data->moveHeadingData.stateTimer = 60;
        self->subPhase = 1;
    }
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    turn = ShortestAngleDelta12(self->rotation.heading, heading);
    if (turn + 128U > 256) {
        data->headingData.heading = (short)heading;
        self->animation = 1;
    } else {
        data->headingData.heading = self->rotation.heading;
    }
    turning = TurnEntityToward((EntityBody *)self, data->headingData.heading, 16);
    if (turning == 0) {
        self->animation = 0;
    }
    position = &self->position.coordinates;
    offScreen = IsOffScreenAndFar(position, 0);
    if (offScreen == 0) {
        data->moveHeadingData.stateTimer--;
        if (data->moveHeadingData.stateTimer == 0) {
            data->headingData.heading = 0;
            ENTITY_START_PHASE(self, 1);
        }
        distance3D = GetDistance3D(&player->position.coordinates, position);
        if ((uint32_t)distance3D < 1024) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        data->moveHeadingData.stateTimer++;
        if (60 < data->moveHeadingData.stateTimer) {
            data->moveHeadingData.stateTimer = 60;
        }
    }
}

/* 0x800EC110 */
void Servbot_Common_FallForward(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 9;
            SetEyesFrame(self, 6);
            data->animationStartFrameData.animation.animationStartFrame = 14;
            data->moodData.behavior.mood = 0;
            data->moodData.behavior.startled = 1;
            self->velocity.y = -384;
            self->velocity.z = 384;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->rotation.heading = data->headingData.heading + ANGLE_180;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (FallAndBounceOnGround(self, self->rotation.heading) != 0) {
                self->animation = 10;
                PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
                self->velocity.z = 0;
                self->airborne = 0;
                data->animationStartFrameData.animation.animationStartFrame &= 0xf1;
                data->moodData.behavior.mood = 2;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                data->moveHeadingData.stateTimer = (signed char)g_servbotLyingTimes[NEXT_RANDOM2() & 0xf];
            }
            break;
        case 3:
            if (--data->moveHeadingData.stateTimer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            if (self->life < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EC32C */
void Servbot_Common_KnockedBack(Actor *self)
{
    uint8_t phase;
    int landed;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 16;
            SetEyesFrame(self, 6);
            data->animationStartFrameData.animation.animationStartFrame = 14;
            data->moodData.behavior.mood = 0;
            data->moodData.behavior.startled = 1;
            self->velocity.y = -512;
            self->velocity.z = -256;
            self->acceleration.y = 64;
            self->rotation.heading = data->headingData.heading;
            self->airborne = 1;
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = FallAndBounceOnGround(self, self->rotation.heading);
            if (landed != 0) {
                if (self->subPhase == 0) {
                    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                    self->velocity.y += self->acceleration.y;
                    self->subPhase = 1;
                    return;
                }
                self->animation = 17;
                self->airborne = 0;
                data->moodData.behavior.mood = 2;
                data->animationStartFrameData.animation.animationStartFrame &= 0xf1;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EC490 */
void Servbot_Common_KnockedBackAfterDefeat(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    self->animation = 16;
    SetEyesFrame(self, 6);
    data->animationStartFrameData.animation.animationStartFrame = 14;
    data->moodData.behavior.mood = 0;
    data->moodData.behavior.startled = 1;
    self->velocity.y = -192;
    self->velocity.z = -256;
    *(volatile uint16_t *)(&self->acceleration.y) = 64;
    self->rotation.heading = data->headingData.heading;
    self->airborne = 1;
    self->step = 8;
    ENTITY_START_PHASE(self, 1);
    Servbot_Common_KnockedBack(self);
}

/* 0x800F93E4 */
unsigned char g_servbotWalkTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* Plain char is unsigned here, so the countdowns and delay tables use signed char. */
/* 0x800EBBB0 */
void Servbot_Common_WalkAround(Actor *self)
{
    signed char value;
    uint32_t heading;
    CarryableActorData *data = PIG_DATA(self);
    value = self->phase;
    switch ((uint8_t)value) {
        case 0:
            self->animation = 4;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -192;
            NEXT_RANDOM2();
            data->moveHeadingData.stateTimer = (short)(signed char)g_servbotWalkTimes[g_randomSeed & 0xf];
            SetEyesFrame(self, 0);
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moodData.behavior.mood = 1;
            data->moodData.behavior.startled = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (data->timerData.contactAndTurn.contact != 0) {
                self->rotation.heading += ANGLE_180;
                data->animationStartFrameData.animation.walkTimer = 30;
                ENTITY_START_PHASE(self, 2);
            } else {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                if ((signed char)data->timerData.contactAndTurn.turnSide != 0) {
                    heading += ANGLE_135;
                } else {
                    heading -= ANGLE_135;
                }
                TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 32);
            }
            break;
        case 2:
            value = --data->animationStartFrameData.animation.walkTimer;
            if (value == 0) {
                ENTITY_START_PHASE(self, 1);
                data->timerData.contactAndTurn.turnSide ^= 1;
            }
            if (data->timerData.contactAndTurn.contact != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    data->moveHeadingData.stateTimer -= 1;
    if (data->moveHeadingData.stateTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F93F4 */
unsigned char g_servbotDazedTimes[16] = {
    15, 30, 15, 30, 15, 15, 30, 15, 15, 30, 45, 15, 15, 30, 15, 30,
};

/* 0x800EBD84 */
void Servbot_Common_Startle(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
            if (self->life >= 0) {
                data->animationStartFrameData.animation.animationStartFrame = 0;
            } else {
                data->animationStartFrameData.animation.animationStartFrame = 7;
            }
            data->moodData.behavior.mood = 2;
            data->moodData.behavior.startled = 1;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 6;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                NEXT_RANDOM2();
                data->moveHeadingData.stateTimer = (short)(signed char)g_servbotDazedTimes[g_randomSeed & 0xf];
                return;
            }
            break;
        case 3:
            data->moveHeadingData.stateTimer -= 1;
            if (data->moveHeadingData.stateTimer == 0) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (self->life < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EB02C */
void Servbot_Shooter_FallBackward(Actor *self)
{
    uint32_t landed;
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            data->shooterFlagsData.shooter.shooterStep = 0;
            self->velocity.y = -384;
            self->velocity.z = -384;
            self->acceleration.y = 64;
            self->rotation.heading = data->headingData.heading;
            self->airborne = 1;
            self->life = 1;
            self->phase = 1;
        case 1:
            landed = Servbot_Shooter_Bounce(self, self->rotation.heading);
            if (landed != 0) {
                self->animation = 6;
                data->shooterFlagsData.shooter.shooterStep = 1;
                self->airborne = 0;
                data->animationStartFrameData.stunTimer = 600;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            data->animationStartFrameData.stunTimer--;
            if (data->animationStartFrameData.stunTimer == 0) {
                self->life = self->maxLife;
                data->shooterFlagsData.shooter.shooterPhase = 1;
                data->shooterFlagsData.shooter.shooterFlags &= ~SERVBOT_SHOOTER_KNOCKED_DOWN;
                SetEyesFrame(self, 0);
                self->animation = 7;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EB190 */
void Servbot_Shooter_FallForward(Actor *self)
{
    int landed;
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 9;
            SetEyesFrame(self, 6);
            data->shooterFlagsData.shooter.shooterStep = 0;
            self->velocity.y = -384;
            self->velocity.z = 384;
            self->acceleration.y = 64;
            self->rotation.heading = data->headingData.heading + ANGLE_180;
            self->airborne = 1;
            self->life = 1;
            self->phase = 1;
        case 1:
            landed = Servbot_Shooter_Bounce(self, self->rotation.heading);
            if (landed != 0) {
                self->animation = 10;
                data->shooterFlagsData.shooter.shooterStep = 1;
                self->airborne = 0;
                data->animationStartFrameData.stunTimer = 600;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            data->animationStartFrameData.stunTimer--;
            if (data->animationStartFrameData.stunTimer == 0) {
                self->life = self->maxLife;
                data->shooterFlagsData.shooter.shooterFlags &= ~SERVBOT_SHOOTER_KNOCKED_DOWN;
                data->shooterFlagsData.shooter.shooterPhase = 1;
                SetEyesFrame(self, 0);
                self->animation = 11;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EB428 */
void Servbot_Shooter_Carried(Actor *self)
{
    LongVector throwVector;
    CarryableActorData *data = PIG_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    if (GetLiftedEntityRelease(self) != 0) {
        BuildOrientationFromVector(&throwVector, 0, -256, -1024);
        self->velocity.x = 0;
        self->velocity.y = (short)throwVector.y;
        self->velocity.z = (short)throwVector.z;
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 1;
        data->shooterFlagsData.shooter.shooterStep = 0;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->phase = 1;
        self->animation = 16;
        data->shooterFlagsData.shooter.shooterPhase = 3;
        Servbot_BounceAfterThrow(self);
    }
}

/* 0x800EB870 */
uint32_t Servbot_Shooter_MoveWithCollision(Actor *self)
{
    uint32_t collision;
    int floorY;
    uint32_t moveResult;
    CarryableActorData *data = PIG_DATA(self);
    moveResult = 0;
    data->shooterFlagsData.shooter.bounceFlags = 0;
    collision = TestEntityMapCollision((EntityBody *)self);
    if ((collision & COLLISION_OFF_MAP) != 0) {
        data->shooterFlagsData.shooter.bounceFlags |= 8;
    }
    if ((int)collision < 0) {
        moveResult = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)moveResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & COLLISION_WALL) != 0) {
            data->shooterFlagsData.shooter.bounceFlags = 1;
        }
        if ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_BOUNCES) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, moveResult);
            if (floorY != 0) {
                data->shooterFlagsData.shooter.bounceFlags |= 2;
            }
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0) {
        if (16 < floorY - self->position.components.y.parts.units) {
            data->shooterFlagsData.shooter.bounceFlags |= 4;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorY;
        return 0;
    }
    if (((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_BOUNCES) == 0) &&
        ((moveResult & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->shooterFlagsData.shooter.bounceFlags |= 2;
    }
    return 0;
}

/* 0x800EAAB4 */
void Servbot_Shooter_GuardHome(Actor *self)
{
    int distance;
    CarryableActorData *data = PIG_DATA(self);
    Servbot_Shooter_TurnTowardPlayer(self);
    if ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_ATTACKING) != 0) {
        self->step = 2;
        PlaySoundAt((signed char)self->spawn.settings.spawnSetting + 0x21c, &self->position.coordinates);
        ENTITY_RESET_PHASE(self);
        return;
    }
    distance = GetActorDistanceToPointXZ(self, &data->parentData.shooter.parent->position.coordinates);
    if (512 <= distance) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    distance = GetActorDistanceToPointXZ(self, &g_cachedPlayerPosition);
    if (distance < 1536) {
        data->moodData.home.homeX++;
        if (90 < data->moodData.home.homeX) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            data->moodData.home.homeX = 0;
            return;
        }
    } else {
        data->moodData.home.homeX = 0;
    }
}

/* 0x800EA960 */
void Servbot_Shooter_RunStep(Actor *self)
{
    uint8_t statusNow;
    uint32_t lifted;
    int fellOff;
    CarryableActorData *data = PIG_DATA(self);
    if (((0 <= self->life) && ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_TAKES_DAMAGE) != 0)) &&
        ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_ATTACKING) == 0)) {
        Servbot_TakeDamageAndPickFall(self);
    }
    g_servbotShooterSteps[self->step](self);
    if ((signed char)data->parentData.shooter.parent->spawn.settings.spawnSetting != 0) {
        data->shooterFlagsData.shooter.shooterFlags |= SERVBOT_SHOOTER_ATTACKING;
    }
    if ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_ATTACKING) != 0) {
        *(short *)&self->spawn.settings.spawnSetting3 += 1;
    }
    statusNow = data->shooterFlagsData.shooter.shooterFlags;
    if ((statusNow & SERVBOT_SHOOTER_NO_SHADOW) == 0) {
        if (((statusNow & SERVBOT_SHOOTER_KNOCKED_DOWN) != 0) && ((statusNow & SERVBOT_SHOOTER_ATTACKING) == 0)) {
            lifted = TryPlayerLiftEntity(self, 0);
            if (lifted != 0) {
                self->step = 9;
                self->phase = 0;
                self->animation = 14;
                data->shooterFlagsData.shooter.shooterPhase = 0;
                data->shooterFlagsData.shooter.shooterFlags =
                    data->shooterFlagsData.shooter.shooterFlags & 0xf3 | SERVBOT_SHOOTER_NO_SHADOW;
            }
        }
        fellOff = Servbot_Shooter_MoveWithCollision(self);
        if (fellOff != 0) {
            if (data->shooterFlagsData.shooter.shooterStep == 1) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (data->shooterFlagsData.shooter.shooterStep == 2) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
}

/* 0x800EB9D0 */
uint32_t Servbot_Shooter_Bounce(Actor *self, uint32_t heading)
{
    if ((PIG_DATA(self)->shooterFlagsData.shooter.bounceFlags & 2) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EAB88 */
void Servbot_Shooter_WalkBackHome(Actor *self)
{
    int homeDistance;
    uint32_t target;
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->velocity.z = -256;
            self->phase = 1;
            break;
        case 1:
            homeDistance =
                GetActorDistanceToPointXZ(self, &PIG_DATA(self)->parentData.shooter.parent->position.coordinates);
            if (homeDistance < 512) {
                self->animation = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if ((signed char)self->spawn.settings.spawnSetting != 0) {
                target = FindEntityInNearbyCells((EntityBody *)self, &PIG_DATA(self)->moodData.home.homeZ, 0);
                if (target != 0) {
                    self->step = 10;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    Servbot_AlignHeadingWithPart(self);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
}

/* 0x800EAF6C */
void Servbot_Shooter_LobShotsInPlace(Actor *self)
{
    uint8_t phase;
    Servbot_Shooter_TurnTowardPlayer(self);
    phase = self->subPhase;
    switch (phase) {
        case 0:
            self->animation = 12;
            self->subPhase = 1;
            break;
        case 1:
            if ((signed char)self->animationPose == 11) {
                Servbot_Shooter_LobShotsAtPlayer(self);
                self->subPhase = 2;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EB2FC */
void Servbot_Shooter_LieStunned(Actor *self)
{
    uint8_t phase;
    CarryableActorData *data = PIG_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 17;
            self->life = 1;
            data->animationStartFrameData.stunTimer = 100;
            self->phase = 1;
        case 1:
            data->animationStartFrameData.stunTimer--;
            if (data->animationStartFrameData.stunTimer == 0) {
                self->life = self->maxLife;
                data->shooterFlagsData.shooter.shooterFlags &= ~SERVBOT_SHOOTER_KNOCKED_DOWN;
                data->shooterFlagsData.shooter.shooterPhase = 1;
                SetEyesFrame(self, 0);
                self->animation = 7;
                self->phase = 2;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->animation = 0;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800EA7D8 */
void Servbot_Shooter_Init(Actor *self)
{
    CarryableActorData *data;
    EntityStats *stats;
    int life;
    data = PIG_DATA(self);
    if (self->phase == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->flags |= ENTITY_VISIBLE;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        stats = g_entityStats[self->type];
        life = stats[self->variant].life;
        self->maxLife = life;
        self->life = life;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->collisionShape = &g_servbotShooterCollisionShape;
        self->extraCollisionShapes = g_servbotShooterExtraCollisionShapes;
        self->extraCollisionShapeCount = 2;
        self->airborne = 0;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->entityCollision = 0;
        data->headingData.heading = 0;
        data->shooterFlagsData.shooter.shooterPhase = 0;
        data->shooterFlagsData.shooter.shooterStep = 0;
        data->moodData.home.homeX = 0;
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            data->moodData.home.homeX = 60;
        } else {
            data->moodData.home.homeX = 50;
        }
        *(uint16_t *)&self->spawn.settings.spawnSetting3 = 0;
        self->spawn.settings.spawnSetting2 = 0;
        data->shooterFlagsData.shooter.shooterFlags =
            (data->shooterFlagsData.shooter.shooterFlags | 0x1e) &
            ~(SERVBOT_SHOOTER_KNOCKED_DOWN | SERVBOT_SHOOTER_NO_SHADOW | SERVBOT_SHOOTER_ATTACKING);
        MarkEntityCell(self->index, 0);
        self->phase++;
        return;
    }
    data->moodData.home.homeX--;
    if (data->moodData.home.homeX < 0) {
        self->state = 1;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        PlaySoundAt((signed char)self->spawn.settings.spawnSetting + 0x21a, &self->position.coordinates);
        data->shooterFlagsData.shooter.shooterPhase = 1;
        data->moodData.home.homeX = 0;
    }
}

/* 0x800EAD1C */
void Servbot_Shooter_LobShots(Actor *self)
{
    EntityPosition *playerPosition = &g_player.position.coordinates;
    EntityPosition *position = &self->position.coordinates;
    CarryableActorData *data = PIG_DATA(self);
    int turn;
    int distance;

    turn = ShortestAngleDelta12(self->rotation.heading, (short)GetHeadingTo(playerPosition, position));
    self->rotation.heading = self->rotation.heading + (short)turn;
    switch (self->subPhase) {
        case 0:
            PlaySoundAt((signed char)self->spawn.settings.spawnSetting + 0x21e, position);
            self->animation = 12;
            self->subPhase = 1;
            break;
        case 1:
            if ((signed char)self->animationPose == 11) {
                Servbot_Shooter_LobShotsAtPlayer(self);
                self->subPhase = 2;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (600 < *(short *)&self->spawn.settings.spawnSetting3) {
                    self->animation = 0;
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    data->shooterFlagsData.shooter.shooterFlags &= ~SERVBOT_SHOOTER_ATTACKING;
                    *(uint16_t *)&self->spawn.settings.spawnSetting3 = 0;
                    return;
                }
                distance = GetActorDistanceToPointXZ(self, playerPosition);
                if (distance < 256) {
                    self->previousAnimation = ANIMATION_NONE;
                    self->subPhase = 0;
                    return;
                }
                self->phase = 0;
                self->subPhase = 0;
                return;
            }
            break;
    }
}

/* 0x800EB57C */
void Servbot_Shooter_FlankThenWalkHome(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    int moveDirection;
    EntityBody *target;
    signed char timer;
    unsigned flankHeading;
    target = (EntityBody *)GetEntityFromLink(data->moodData.home.homeZ);
    moveDirection = data->moodData.home.homeZ;
    if (self->phase == 0) {
        ChooseRelativeMoveDirection(self, &PIG_DATA(self)->moodData.home.homeZ);
        self->phase = 1;
        self->spawn.settings.spawnSetting2 = 30;
    }
    if ((moveDirection & RELATIVE_MOVE_FLANK) != 0) {
        flankHeading = GetFlankHeading(self, target, (uint16_t *)&PIG_DATA(self)->moodData.home.homeZ, 64);
        TurnEntityToward((EntityBody *)self, flankHeading, 256);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    timer = self->spawn.settings.spawnSetting2 - 1;
    self->spawn.settings.spawnSetting2 = timer;
    if ((timer == 0) || ((signed char)target->flags == 0)) {
        self->spawn.settings.spawnSetting2 = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EAE84 */
void Servbot_Shooter_FlankTarget(Actor *self)
{
    EntityBody *target;
    signed char timer;
    int moveDirection;
    CarryableActorData *data = PIG_DATA(self);
    int flankHeading;
    target = (EntityBody *)GetEntityFromLink(data->moodData.home.homeZ);
    moveDirection = data->moodData.home.homeZ;
    if (self->subPhase == 0) {
        ChooseRelativeMoveDirection(self, &PIG_DATA(self)->moodData.home.homeZ);
        self->subPhase = 1;
        self->spawn.settings.spawnSetting2 = 30;
    }
    if ((4 & moveDirection) != 0) {
        flankHeading = GetFlankHeading(self, target, (uint16_t *)&PIG_DATA(self)->moodData.home.homeZ, 64);
        TurnEntityToward((EntityBody *)self, flankHeading, 256);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    timer = self->spawn.settings.spawnSetting2 - 1;
    self->spawn.settings.spawnSetting2 = timer;
    if ((timer == 0) || (0 == (signed char)target->flags)) {
        self->spawn.settings.spawnSetting2 = 0;
        self->phase = 0;
        self->subPhase = 0;
    }
}

/* 0x800EBC88 */
void Servbot_Shooter_LobShotsAtPlayer(Actor *self)
{
    SceneObject *shot;
    int side;
    LongVector muzzle;
    EntityRotation rotation;
    EntityPosition target;
    rotation.pitch = self->rotation.pitch;
    rotation.heading = self->rotation.heading;
    rotation.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&rotation, 0, -768, -512);
    target = g_player.position.coordinates;
    target.y.parts.units -= 90;
    side = -1;
    do {
        shot = CreateStageObject();
        if (shot != 0) {
            shot->flags = ENTITY_ACTIVE;
            shot->type = 7;
            shot->variant = 0;
            shot->spawnFlags |= 2;
            shot->position.components.x.value = self->position.components.x.value + muzzle.x;
            shot->position.components.y.value = self->position.components.y.value + muzzle.y;
            shot->position.components.z.value = self->position.components.z.value + muzzle.z;
            shot->rotation.pitch = 0;
            shot->rotation.heading = (short)(side * 256) + self->rotation.heading;
            shot->rotation.roll = 0;
            shot->moveHeading = 48;
            shot->velocity.x = 0;
            shot->velocity.y = (short)CalcArcSpeedY(&shot->position.coordinates, &target, 512, 48, 2048);
            shot->velocity.z = -512;
            shot->acceleration.y = 48;
            shot->spawn.values.spawnValue = g_entityStats[self->type][self->variant].attackDamage;
            shot->spawn.values.spawnValue2 = 0xffff;
        }
        side++;
    } while (side < 2);
}

/* 0x800EBB14 */
void Servbot_Shooter_TurnTowardPlayer(Actor *self)
{
    int turn;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    turn = ShortestAngleDelta12(self->rotation.heading, (short)heading);
    if (64 <= turn) {
        self->rotation.heading += 64;
        return;
    }
    if (turn <= -64) {
        self->rotation.heading -= 64;
        return;
    }
    self->rotation.heading = self->rotation.heading + (short)turn;
}

/* 0x800EAC98 */
void Servbot_Shooter_StartCharge(Actor *self)
{
    self->velocity.z = -640;
    self->animation = 2;
    self->phase = 1;
    self->subPhase = 0;
}

/* 0x800EACB8 */
void Servbot_Shooter_ChargeTowardPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int playerDistance;
    Servbot_TurnTowardPlayer(self);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    playerDistance = GetActorDistanceToPointXZ(self, &g_cachedPlayerPosition);
    if (playerDistance < 256) {
        self->phase = 2;
        self->subPhase = 0;
    }
}

/* 0x800EA6AC */
void UpdateServbot_Shooter(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    CarryableActorData *data = PIG_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotShooterStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        Servbot_UpdateHitSpheres(self);
        if (((self->flags & ENTITY_VISIBLE) != 0) &&
            ((data->shooterFlagsData.shooter.shooterFlags & SERVBOT_SHOOTER_NO_SHADOW) == 0)) {
            AddShadow((EntityBody *)self, 48, 192, 0);
        }
    }
}

/* 0x800EAC5C */
void Servbot_Shooter_RunChargePhases(Actor *self)
{
    g_servbotShooterChargePhases[(uint32_t)self->phase](self);
}

/* 0x800EB3EC */
void Servbot_Shooter_RunCarriedPhases(Actor *self)
{
    g_servbotShooterCarriedPhases[(uint32_t)self->phase](self);
}

/* 0x800F93AC */
ActorFunc g_servbotCommonSteps[14] = {
    Servbot_Common_DropIn,
    Servbot_Common_ChooseWalkOrStartle,
    Servbot_Common_WalkAround,
    Servbot_Common_Startle,
    Servbot_Common_FallBackward,
    Servbot_Common_GetUpFromBack,
    Servbot_Common_FallForward,
    Servbot_Common_GetUpFromFront,
    Servbot_Common_KnockedBack,
    Servbot_Common_KnockedBackAfterDefeat,
    Servbot_Common_SpawnRisingSmokeRandomly,
    Servbot_Common_HopBackward,
    Servbot_Common_FallAfterBump,
    Servbot_Common_WatchThenHop,
};
