#include "angles.h"
#include "bola_kon.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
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
#include "geetz_wingtip_trail_work.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "snow_rabbit_collision.h"
#include "snow_rabbit_states.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800ED490 */
void UpdateSnowRabbit(Actor *self)
{
    SnowRabbitData *data;
    EntityStats *stats;
    int flags;
    void *bodyPosition;
    uint32_t hitKind;
    uint32_t damage;
    self->previousAnimation = self->animation;
    data = (SnowRabbitData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_snowRabbitStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            WriteOriginalStackAfterPoseDecode(0x1F800360, self, OriginalActorAddress(self) + 0x14C); /* original stack */
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        stats = g_entityStats[self->type];
        flags = *(signed char *)&data->status;
        bodyPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((flags & SNOW_RABBIT_NO_HIT_SPHERE) == 0) {
            if (self->state != 3) {
                if ((flags & SNOW_RABBIT_HURTS_ON_TOUCH) == 0) {
                    if ((flags & SNOW_RABBIT_ATTACKING) == 0) {
                        damage = stats->contactDamage;
                        hitKind = HIT_NO_DANGER_WARNING | HIT_BODY;
                    } else {
                        /* Attacking contact keeps damage only in the Japanese version. */
#if MML2_REGION_JP
                        damage = stats->attackDamage;
                        hitKind = HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_NO_LOCK_ON;
#else
                        damage = 0;
                        hitKind = HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_TOUCH;
#endif
                    }
                    if (g_dialogueEvent.active != 0) {
                        damage = 0;
                    }
                    AddHitSphere(bodyPosition, &data->hit,
                                 (uint32_t)self->index << 24 |
                                     (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x400014),
                                 hitKind | damage);
                } else {
                    AddHitSphere(bodyPosition, &data->hit,
                                 (uint32_t)self->index << 24 |
                                     (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 stats->stunDamage | (HIT_FROM_PLAYER | HIT_NO_DANGER_WARNING));
                }
            } else {
                AddHitSphere(bodyPosition, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400016),
                             HIT_NO_DANGER_WARNING | HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            WriteOriginalStackForSnowRabbitShadow(self); /* original stack */
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800EE560 */
uint32_t SnowRabbit_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision((struct EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->status & SNOW_RABBIT_BOUNCES) != 0) {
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
                data->contact |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= 2;
            }
        }
    }
    result = GetEntityFloorHeight((struct EntityBody *)self);
    if (self->airborne == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if ((data->status & SNOW_RABBIT_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800EDC58 */
void SnowRabbit_FleeFromPlayer(Actor *self)
{
    int distance;
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x60;
            self->velocity.z = -480;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 9;
            self->phase++;
            break;
        case 1:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if ((data->contact & 3) != 0) {
                data->targetHeading = self->rotation.heading;
            }
            if (data->timer != 0) {
                data->timer--;
            } else {
                distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if (distance < 512) {
                    data->timer = 64;
                    NEXT_RANDOM2();
                    if ((g_randomSeed & 1) != 0) {
                        data->targetHeading += ANGLE_90;
                    } else {
                        data->targetHeading -= ANGLE_90;
                    }
                } else {
                    data->timer = 16;
                    NEXT_RANDOM2();
                    if ((g_randomSeed & 1) != 0) {
                        data->targetHeading += ANGLE_45;
                    } else {
                        data->targetHeading -= ANGLE_45;
                    }
                }
            }
            break;
    }
    distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    WriteOriginalStackAfterDistance(0x1F800360, &self->position, &g_player.position, 0x800EDDFC); /* original stack */
    if (distance > 4096 && (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE180 */
void SnowRabbit_CarryUntilThrown(Actor *self)
{
    uint32_t release;
    LongVectorHalves throwVelocity;
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 6;
        self->rotation.roll = 0;
        ResetScale(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~SNOW_RABBIT_NO_HIT_SPHERE;
        data->turnStep = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.halves.y.low;
            self->velocity.z = (short)throwVelocity.halves.z.low;
            data->status |= SNOW_RABBIT_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = 768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnStep;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        ORIGINAL_STACK_PAIR(0x1F800360, 1, 0x800EE288); /* original stack */
        SnowRabbit_FlyAfterThrow(self);
    }
}

/* 0x800ED784 */
void SnowRabbit_RunStep(Actor *self)
{
    int result;
    uint32_t lifted;
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    if ((data->status & SNOW_RABBIT_IGNORES_HITS) == 0) {
        result = SnowRabbit_CheckHit(self);
        if (result != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_snowRabbitSteps[self->step](self);
    result = SnowRabbit_MoveWithCollision(self);
    if (result != 0) {
        self->airborne = 1;
        if ((data->status & SNOW_RABBIT_NO_FALL) == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (self->life >= 0) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 2);
            data->status |= SNOW_RABBIT_NO_HIT_SPHERE;
        }
    }
}

/* 0x800ED86C */
void SnowRabbit_HaltThenWander(Actor *self)
{
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    SnowRabbit_HaltWithMotion8(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE13C */
void SnowRabbit_RunCarriedStep(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_snowRabbitCarriedSteps[self->step](self);
}

/* 0x800ED8AC */
void SnowRabbit_HaltWithMotion8(Actor *self)
{
    self->animation = 8;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800EE3DC */
uint32_t MoveSnowRabbitWithBounce(Actor *self, uint32_t heading)
{
    if ((SNOW_RABBIT_DATA(self)->contact & 4) != 0) {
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

/* 0x800EDE3C */
void SnowRabbit_FallToGround(Actor *self)
{
    int landed;
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x48;
            self->phase = 1;
            self->animation = 7;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = MoveSnowRabbitWithBounce(self, self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EDECC */
void SnowRabbit_KnockedBack(Actor *self)
{
    SnowRabbitData *data = (SnowRabbitData *)&self->data;
    int hitStrength;
    int landed;
    Unit *puff;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->status = 0x4e;
            self->animation = 2;
            self->rotation.heading = data->turnStep + ANGLE_180;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            self->velocity.z = 512;
            self->acceleration.z = -20;
            self->velocity.x = 0;
            self->acceleration.y = 64;
            hitStrength = data->hit.flags & HIT_DAMAGE;
            if (hitStrength > 48) {
                hitStrength = 48;
            }
            if (hitStrength < 32) {
                hitStrength = 32;
            }
            if (self->airborne != 0) {
                self->velocity.y -= (short)(hitStrength << 4);
            } else {
                self->velocity.y = -(short)(hitStrength << 4);
            }
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ORIGINAL_STACK(0x1F800360) = 0x800EDFD0; /* original stack */
            ResetScale(self);
            return;
        case 1:
            landed = MoveSnowRabbitWithBounce(self, self->rotation.heading);
            ORIGINAL_STACK(0x1F800360) = OriginalActorAddress(self); /* original stack */
            if (landed != 0) {
                self->animation = 3;
                self->phase++;
                return;
            }
            break;
        case 2:
            landed = MoveSnowRabbitWithBounce(self, self->rotation.heading);
            ORIGINAL_STACK(0x1F800360) = OriginalActorAddress(self); /* original stack */
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 4;
#if MML2_REGION_JP
                data->status &= ~(SNOW_RABBIT_NO_FALL | SNOW_RABBIT_BOUNCES);
#else
                data->status &= ~(SNOW_RABBIT_IGNORES_HITS | SNOW_RABBIT_NO_FALL | SNOW_RABBIT_BOUNCES);
#endif
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            ORIGINAL_STACK(0x1F800360) = (g_frameCounter & 1) != 0 ? 0x800EE094 : OriginalActorAddress(self); /* original stack */
            if ((g_frameCounter & 1) != 0 && (puff = CreateCommonUnit(), puff != 0)) {
                puff->flags = 1;
                puff->type = 0;
                puff->variant = 3;
                puff->spawnFlags |= 6;
                puff->position.x = self->position.components.x.parts.units;
                puff->position.y = self->position.components.y.parts.units;
                puff->position.z = self->position.components.z.parts.units;
                puff->spawn.values.spawnValue = 0x40;
            }
            if (self->velocity.z <= 0) {
#if MML2_REGION_JP
                if (AdjustReputation(-500) == 2) {
                    ENTITY_START_STATE(self, 3);
                } else
#else
                AdjustReputation(-500);
#endif
                {
                    self->rotation.heading += ANGLE_180;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
}

/* 0x800EE46C */
void SnowRabbit_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        data->timer = 1;
    }
    data->timer--;
    if (data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}

/* 0x800F0F68 */
ActorFunc g_snowRabbitStates[4] = {
    SnowRabbit_Init,
    SnowRabbit_RunStep,
    SnowRabbit_RunCarriedStep,
    SnowRabbit_Die,
};

/* 0x800F0F78 */
ActorFunc g_snowRabbitSteps[5] = {
    SnowRabbit_HaltThenWander, SnowRabbit_Wander,      SnowRabbit_FleeFromPlayer,
    SnowRabbit_FallToGround,   SnowRabbit_KnockedBack,
};

/* 0x800F0F8C */
ActorFunc g_snowRabbitCarriedSteps[2] = {
    SnowRabbit_CarryUntilThrown,
    SnowRabbit_FlyAfterThrow,
};

/* 0x800F0F94 */
int16_t g_unusedSnowRabbitThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800EE52C */
uint32_t SnowRabbit_CheckHit(Actor *self)
{
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    if ((data->hit.flags & HIT_DAMAGE) == 0) {
#if MML2_REGION_JP
        goto miss;
#else
        if ((data->hit.flags & HIT_TOUCH) == 0) {
            goto miss;
        }
#endif
    }
    data->turnStep = data->hitHeading;
    self->tint = ENTITY_TINT_FLASH;
    return 1;
miss:
    return 0;
}

/* 0x800EE2AC */
void SnowRabbit_FlyAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SnowRabbitData *data = SNOW_RABBIT_DATA(self);
    if (self->phase == 0) {
        data->turnStep = self->rotation.heading;
        self->phase++;
    }
    if ((SNOW_RABBIT_DATA(self)->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0 && self->life >= 0) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        data->status |= SNOW_RABBIT_NO_HIT_SPHERE;
    }
    if (MoveSnowRabbitWithBounce(self, data->turnStep) != 0) {
        if (self->subPhase < 2) {
            self->subPhase++;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        } else {
            ENTITY_START_STATE(self, 0x201);
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    SnowRabbit_MoveWithCollision(self);
    if ((data->contact & (SNOW_RABBIT_CONTACT_WALL_X | SNOW_RABBIT_CONTACT_WALL_Z)) != 0) {
        data->turnStep += ANGLE_180;
    }
}

/* 0x800ED698 */
void SnowRabbit_Init(Actor *self)
{
    SnowRabbitData *data;
    int oldEngineFlags;
    int type;
    EntityStats *stats;
    int life;
    data = (SnowRabbitData *)&self->data;
    self->flags |= ENTITY_VISIBLE;
    ORIGINAL_STACK(0x1F800360) = OriginalActorAddress(self); /* original stack */
    ORIGINAL_STACK(0x1F800368) = OriginalActorAddress(self) + 0x14C; /* original stack */
    ORIGINAL_STACK(0x1F800370) = ORIGINAL_EVENT_SCENE_ADDRESS; /* original stack */
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = g_entityStats[type];
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_snowRabbitCollisionShape;
    self->extraCollisionShapes = g_snowRabbitExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0F50 */
CollisionShape g_snowRabbitCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F0F5C */
CollisionCylinder g_snowRabbitExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800ED8DC */
void SnowRabbit_Wander(Actor *self)
{
    EntityPosition *position;
    SnowRabbitData *data = (SnowRabbitData *)&self->data;
    int angleToPlayer;
    int watchArc;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
            }
            break;
        case 2:
            NEXT_RANDOM2();
            if ((g_randomSeed & 3) == 0) {
                self->animation = 1;
                self->phase = 1;
            } else {
                NEXT_RANDOM2();
                if ((g_randomSeed & 0xf) == 0) {
                    self->animation = 0;
                    self->phase = 1;
                } else {
                    NEXT_RANDOM2();
                    if ((g_randomSeed & 3) == 0) {
                        seed = NEXT_RANDOM2();
                        data->targetHeading = self->rotation.heading + (seed & 0x3ff) - ANGLE_45;
                        self->animation = 9;
                        self->velocity.z = -256;
                        self->phase = 3;
                    } else {
                        seed = NEXT_RANDOM2();
                        data->targetHeading = self->rotation.heading + (seed & 0x3ff) - ANGLE_45;
                        self->animation = 8;
                        self->velocity.z = -64;
                        self->phase = 3;
                    }
                }
            }
            break;
        case 3:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if ((data->contact & (SNOW_RABBIT_CONTACT_WALL_X | SNOW_RABBIT_CONTACT_WALL_Z)) != 0) {
                switch (self->subPhase) {
                    case 0:
                        NEXT_RANDOM2();
                        if ((g_randomSeed & 1) != 0) {
                            data->turnStep = 32;
                        } else {
                            data->turnStep = -32;
                        }
                        self->subPhase = 1;
                    case 1:
                        data->targetHeading += data->turnStep;
                }
            } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 1) != 0) {
                    self->animation = 0;
                    self->phase = 1;
                    self->subPhase = 0;
                }
            }
            break;
    }
    position = &self->position.coordinates;
    angleToPlayer =
        (self->rotation.heading & ANGLE_MASK) - (GetHeadingTo(&g_player.position.coordinates, position) & ANGLE_MASK);
    if ((uint32_t)(angleToPlayer + ANGLE_180) > ANGLE_360) {
        angleToPlayer = (-angleToPlayer ^ 0xfff) + 1;
    }
    watchArc = ANGLE_90;
    if (self->animation == 1) {
        watchArc = ANGLE_135;
    }
    ORIGINAL_STACK(0x1F800360) = (uint32_t)(watchArc + angleToPlayer) < (uint32_t)(watchArc * 2) ? 0x800EDBFC : 0x800EDBA4; /* original stack */
    if ((uint32_t)(angleToPlayer + watchArc) < (uint32_t)(watchArc * 2) &&
        GetDistanceXZ(&g_player.position.coordinates, position) < 1024) {
        if (angleToPlayer < 0) {
            data->targetHeading = self->rotation.heading + ANGLE_90;
        } else {
            data->targetHeading = self->rotation.heading - ANGLE_90;
        }
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
