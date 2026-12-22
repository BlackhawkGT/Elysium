#include "actor_animation_status.h"
#include "actor_motion_views.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "mandomantal.h"
#include "mandomantal_follow_route.h"
#include "mandomantal_route.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800ED318 */
void Mandomantal_Init(Actor *self)
{
    int attached;
    MandomantalData *data = MANDOMANTAL_DATA(self);
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->maxLife = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->life = (uint16_t)g_entityStats[self->type][self->statsRow].stunDamage;
    self->collisionShape = &g_mandomantalCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->animationFrame = 0;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 0);
    ResetScale(self);
}

/* 0x800EE574 */
uint32_t Mandomantal_TakeHit(Actor *self)
{
    uint32_t hit;
    int damage;
    int died;
    hit = MANDOMANTAL_DATA(self)->hit.flags;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            damage = hit & HIT_DAMAGE;
        }
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
        if ((hit & HIT_HEAVY) != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800EE610 */
int Mandomantal_TakeChipDamage(Actor *self)
{
    int damage;
    uint32_t hit = MANDOMANTAL_DATA(self)->hit.flags;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            damage = 1;
        }
        if (AddEntityLife(self, -damage) != 0) {
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800ED430 */
void Mandomantal_RunStep(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_mandomantalSteps[self->step](self);
    Mandomantal_MoveWithCollision(self);
}

/* 0x800ED008 */
void UpdateMandomantal(Actor *self)
{
    MandomantalData *data;
    EntityStats *stats;
    uint32_t touchDamage;
    int flags;
    uint32_t noLockOn;
    PaddedShortVector partPoint;
    ShortVector onPart;
    self->previousAnimation = self->animation;
    data = MANDOMANTAL_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_mandomantalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        }
        UpdateAnimationRootTransform(self);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 256;
        TransformPointByModelPart(self, 7, &onPart, &partPoint);
        *(PaddedShortVector *)&self->acceleration = partPoint;
        onPart.x = 0;
        onPart.y = 160;
        onPart.z = 192;
        TransformPointByModelPart(self, 0, &onPart, &partPoint);
        self->pitchSpeed = partPoint.x;
        self->turnSpeed = partPoint.y;
        self->pitchAcceleration = partPoint.z;
        if ((signed char)data->phaseTimer != 0)
            data->phaseTimer--;
        if (data->phase != 0)
            Mandomantal_SpawnElectricBall(self);
        stats = &g_entityStats[self->type][self->statsRow];
        data->hit.flags = 0;
        flags = data->status;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        onPart.x = 0;
        onPart.y = 64;
        onPart.z = -64;
        touchDamage = stats->contactDamage;
        TransformPointByModelPart(self, 0, &onPart, &partPoint);
        noLockOn = ((flags & MANDOMANTAL_NO_LOCK_ON) != 0) << 19;
        AddHitSphere(&partPoint.x, &data->hit, ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY | noLockOn | 0x14,
                     touchDamage | HIT_BODY);
        if ((flags & MANDOMANTAL_ATTACKING) != 0) {
            onPart.x = 0;
            onPart.y = 0;
            onPart.z = -128;
            TransformPointByModelPart(self, 0, &onPart, &partPoint);
            AddHitSphere(&partPoint.x, &data->hit,
                         ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | noLockOn | 0x28,
                         touchDamage | (HIT_KNOCKDOWN | HIT_BODY));
        }
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = -32;
        AddShadow((EntityBody *)self, 150, 672, 0);
        QueueCollisionProbe(self, 1, 0, 0);
    }
}

/* 0x800EE220 */
void Mandomantal_Defeated(Actor *self)
{
    Unit *debris;
    int remaining;
    int angle;
    int radius;
    int16_t *velocityAngle;
    MandomantalData *data = MANDOMANTAL_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->phase) {
        case 0:
            data->status = -0x7e;
            self->phase = 1;
            self->animation = 4;
            data->animationFrame = 0;
            velocityAngle = &rcossin_tbl[3072];
            *(uint32_t *)&self->velocity = 0;
            self->velocity.y = velocityAngle[0] * 0x80 >> 12;
            self->velocity.z = velocityAngle[1] * 0x80 >> 12;
        case 1:
            switch (self->subPhase) {
                case 0:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 5;
                        self->subPhase = 1;
                    }
                    break;
                case 1:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 6;
                        self->subPhase = 2;
                    }
                    break;
                case 2:
                    if (data->contact & MANDOMANTAL_HIT_FLOOR_OR_CEILING) {
                        ENTITY_START_PHASE(self, 2);
                    }
                    break;
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y,
                                  self->velocity.z);
            if (self->rotation.roll < -16) {
                self->rotation.roll += 16;
            } else if (self->rotation.roll > 16) {
                self->rotation.roll -= 16;
            } else {
                self->rotation.roll = 0;
            }
            Mandomantal_MoveWithCollision(self);
            break;
        case 2:
            switch (self->subPhase) {
                case 0:
                    data->timer = 8;
                    self->animation = 7;
                    self->subPhase = 1;
                    break;
                case 1:
                    remaining = 5;
                    do {
                        remaining--;
                        NEXT_RANDOM2();
                        angle = (g_randomSeed & ANGLE_MASK) - 1365;
                        NEXT_RANDOM2();
                        radius = (g_randomSeed & 0x3f) + 128;
                        debris = CreateCommonUnit();
                        if (debris != 0) {
                            debris->flags = 1;
                            debris->type = 3;
                            debris->variant = 0x1d;
                            debris->spawnFlags |= 6;
                            debris->position.x = (radius * (&rcossin_tbl[1])[(angle & ANGLE_MASK) * 2] >> 12) +
                                                 self->position.components.x.parts.units;
                            debris->position.y = self->position.components.y.parts.units;
                            debris->position.z = (radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12) +
                                                 self->position.components.z.parts.units;
                            debris->spawn.values.spawnValue = (NEXT_RANDOM2() & 0xfff) + 0x40;
                        }
                    } while (remaining != 0);
                    if (--data->timer == 0) {
                        self->subPhase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            break;
    }
}

/* 0x800EE7D8 */
void Mandomantal_SpawnElectricBall(Actor *self)
{
    EntityStats *stats;
    MandomantalData *data;
    Model *model;
    data = MANDOMANTAL_DATA(self);
    if (0 != (signed char)data->phaseTimer) {
        return;
    }
    stats = g_entityStats[self->type] + self->statsRow;
    switch ((signed char)data->phase) {
        case 1:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 0;
                model->position.components.x.parts.units = self->acceleration.x;
                model->position.components.y.parts.units = self->acceleration.y;
                model->position.components.z.parts.units = self->acceleration.z;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->attackDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer += 96;
            break;
        case 2:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 4;
                model->position.components.x.parts.units = self->acceleration.x;
                model->position.components.y.parts.units = self->acceleration.y;
                model->position.components.z.parts.units = self->acceleration.z;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->attackDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer = (signed char)data->phaseTimer - 128;
            break;
        case 3:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x5a;
                model->subtype = 0;
                model->spawnFlags |= 6;
                model->variant = 1;
                model->position.components.x.parts.units = self->pitchSpeed;
                model->position.components.y.parts.units = self->turnSpeed;
                model->position.components.z.parts.units = self->pitchAcceleration;
                model->rotation.pitch = 0;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->spawn.settings.spawnSetting3 = stats->shotDamage;
                model->spawn.settings.spawnSetting4 = self->index;
            }
            data->phaseTimer += 96;
            break;
    }
    data->phase = 0;
}

/* 0x800ED8E4 */
void Mandomantal_SwimAndRam(Actor *self)
{
    MandomantalData *data = MANDOMANTAL_DATA(self);
    Player *player = &g_player;
    EntityPosition goal;
    int turnLeft;
    short height;
    uint8_t status;
    uint32_t pitchIndex;
    uint32_t heading;
    int stuck;
    int playerStanding;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->phase = 1;
            self->animation = 0;
            data->animationFrame = 0;
            *(int *)&self->velocity = 0;
            self->velocity.z = -128;
        case 1:
            goal.x.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].x;
            goal.z.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].z;
            if (ACTOR_ANIMATION_POSE(self) == 0) {
                PlaySoundAt(SOUND_MANDOMANTAL_SWIM, &self->position.coordinates);
            }
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            turnLeft = TurnEntityToward((EntityBody *)self, heading, 8);
            if ((data->status & MANDOMANTAL_AVOIDING_WALL) == 0 &&
                (data->contact & (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z)) != 0) {
                stuck = 0;
                if (data->contact & MANDOMANTAL_CONTACT_WALL_X) {
                    if ((self->position.components.z.parts.units - self->previousPosition.z.parts.units < 0
                             ? self->previousPosition.z.parts.units - self->position.components.z.parts.units
                             : self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 4) {
                        stuck = 1;
                    }
                } else {
                    if ((self->position.components.x.parts.units - self->previousPosition.x.parts.units < 0
                             ? self->previousPosition.x.parts.units - self->position.components.x.parts.units
                             : self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 4) {
                        stuck = 1;
                    }
                }
                if (stuck) {
                    data->status |= MANDOMANTAL_AVOIDING_WALL;
                    data->previousRoutePoint = data->routePoint;
                    data->timer = 48;
                    NEXT_RANDOM2();
                    data->routePoint =
                        g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                            .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
                }
            } else if (data->timer == 0) {
                data->status &= ~MANDOMANTAL_AVOIDING_WALL;
            } else {
                data->timer--;
            }
            if (self->position.components.y.parts.units > -704) {
                height = self->position.components.y.parts.units - 4;
                self->position.components.y.parts.units = height;
                if (height < -704) {
                    self->position.components.y.parts.units = -704;
                }
            } else {
                height = self->position.components.y.parts.units + 4;
                self->position.components.y.parts.units = height;
                if (height > -704) {
                    self->position.components.y.parts.units = -704;
                }
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (turnLeft > 16) {
                self->rotation.roll -= 4;
                if (self->rotation.roll < -ANGLE_45) {
                    self->rotation.roll = -ANGLE_45;
                }
            } else if (turnLeft < -16) {
                self->rotation.roll += 4;
                if (self->rotation.roll > ANGLE_45) {
                    self->rotation.roll = ANGLE_45;
                }
            } else if (self->rotation.roll < -4) {
                self->rotation.roll += 4;
            } else if (self->rotation.roll > 4) {
                self->rotation.roll -= 4;
            } else {
                self->rotation.roll = 0;
            }
            if ((uint16_t)(self->position.components.x.parts.units - (goal.x.parts.units - 96)) < 192 &&
                (uint16_t)(self->position.components.z.parts.units - (goal.z.parts.units - 96)) < 192) {
                data->previousRoutePoint = data->routePoint;
                NEXT_RANDOM2();
                data->routePoint =
                    g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                        .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
            }
            playerStanding = IsPlayerStandingOnEntity(self);
            NEXT_RANDOM2();
            if ((g_randomSeed & 7) == 0) {
                if (playerStanding == 0) {
                    NEXT_RANDOM2();
                    data->phase = (uint8_t)(g_randomSeed >> 8) & 3;
                } else {
                    NEXT_RANDOM2();
                    data->phase = ((uint8_t)(g_randomSeed >> 8) & 1) + 1;
                }
            }
            if (playerStanding == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 0xf) == 0 && (uint32_t)(player->position.components.x.parts.units + 1024) < 2048 &&
                    (uint32_t)(player->position.components.z.parts.units + 1024) < 2048 &&
                    self->position.components.y.parts.units < -512 &&
                    ((uint32_t)(self->position.components.x.parts.units + 1280) < 2560) ^
                        ((uint32_t)(self->position.components.z.parts.units + 1280) < 2560)) {
                    self->headPitchData.targetX = player->position.components.x.parts.units;
                    self->moveHeading = player->position.components.z.parts.units;
                    self->phase = 2;
                }
            }
            break;
        case 2:
            goal = player->position.coordinates;
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            turnLeft = TurnEntityToward((EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (turnLeft > 16) {
                self->rotation.roll -= 16;
                if (self->rotation.roll < -ANGLE_45) {
                    self->rotation.roll = -ANGLE_45;
                }
            } else if (turnLeft < -16) {
                self->rotation.roll += 16;
                if (self->rotation.roll > ANGLE_45) {
                    self->rotation.roll = ANGLE_45;
                }
            } else if (self->rotation.roll < -16) {
                self->rotation.roll += 16;
            } else if (self->rotation.roll > 16) {
                self->rotation.roll -= 16;
            } else {
                self->rotation.roll = 0;
            }
            if ((uint32_t)(turnLeft + 16) < 32 && self->rotation.roll == 0) {
                self->headPitchData.targetX = goal.x.parts.units = player->position.components.x.parts.units;
                goal.y.parts.units = -128;
                self->moveHeading = goal.z.parts.units = player->position.components.z.parts.units;
                self->velocity.z = 512;
                pitchIndex = GetPitchTo(&goal, &self->position.coordinates) & ANGLE_MASK;
                self->velocity.y = (self->velocity.z * rcossin_tbl[pitchIndex * 2] >> 12);
                self->velocity.z = (self->velocity.z * *(rcossin_tbl + pitchIndex * 2 + 1) >> 12);
                if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) <
                    (self->velocity.z < 0 ? -self->velocity.z : self->velocity.z) >> 1) {
                    self->animation = 1;
                    ENTITY_START_PHASE(self, 3);
                } else {
                    self->velocity.z = -128;
                    self->phase = 1;
                }
            } else if (IsPlayerStandingOnEntity(self) != 0) {
                self->phase = 1;
            } else {
                NEXT_RANDOM2();
                if ((g_randomSeed & 7) == 0) {
                    NEXT_RANDOM2();
                    data->phase = (uint8_t)(g_randomSeed >> 8) & 3;
                }
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    data->status |= (MANDOMANTAL_IGNORES_HITS | MANDOMANTAL_ATTACKING);
                    self->subPhase++;
                case 1:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 2;
                        PlaySoundAt(SOUND_MANDOMANTAL_RAM, &self->position.coordinates);
                        self->subPhase++;
                    }
                    break;
                case 2:
                    if (data->contact &
                        (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z | MANDOMANTAL_HIT_FLOOR_OR_CEILING)) {
                        self->animation = 3;
                        self->subPhase++;
                    }
                    break;
                case 3:
                    self->velocity.z += 32;
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        data->status &= ~(MANDOMANTAL_IGNORES_HITS | MANDOMANTAL_ATTACKING);
                        self->velocity.z = -128;
                        self->animation = 0;
                        ENTITY_START_PHASE(self, 1);
                    }
                    break;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
    }
    status = data->status;
    if ((status & MANDOMANTAL_IGNORES_HITS) == 0) {
        if (Mandomantal_TakeHit(self) != 0) {
            data->status |= MANDOMANTAL_IGNORES_HITS;
            self->animation = 4;
        }
    } else if ((status & MANDOMANTAL_ATTACKING) == 0 && (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
        data->status = status & ~MANDOMANTAL_IGNORES_HITS;
        self->animation = 0;
    }
}

/* 0x800EE684 */
uint32_t Mandomantal_MoveWithCollision(Actor *self)
{
    MandomantalData *data = MANDOMANTAL_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= MANDOMANTAL_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= MANDOMANTAL_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= MANDOMANTAL_HIT_FLOOR_OR_CEILING;
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= MANDOMANTAL_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= MANDOMANTAL_CONTACT_WALL_Z;
            }
        }
    }
    return 0;
}

/* 0x800ED484 */
void Mandomantal_SwimCalmly(Actor *self)
{
    EntityPosition goal = {0}; /* original stack */
    MandomantalData *data = MANDOMANTAL_DATA(self);
    int turnLeft;
    int barelyMoved;
    short currentRoll;
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(int *)&self->velocity = 0;
        self->velocity.z = -128;
        data->previousRoutePoint = 0;
        NEXT_RANDOM2();
        data->routePoint =
            g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
    }
    goal.x.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].x;
    goal.z.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].z;
    if ((signed char)self->animationPose == 0) {
        PlaySoundAt(SOUND_MANDOMANTAL_SWIM, &self->position.coordinates);
    }
    if ((data->status & MANDOMANTAL_AVOIDING_WALL) == 0 &&
        (data->contact & (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z)) != 0) {
        barelyMoved = 0;
        if (data->contact & MANDOMANTAL_CONTACT_WALL_X) {
            if (((self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 0
                     ? self->previousPosition.z.parts.units - self->position.components.z.parts.units
                     : self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 4)
                barelyMoved = 1;
        } else {
            if (((self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 0
                     ? self->previousPosition.x.parts.units - self->position.components.x.parts.units
                     : self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 4)
                barelyMoved = 1;
        }
        if (barelyMoved != 0) {
            data->timer = 48;
            data->status |= MANDOMANTAL_AVOIDING_WALL;
            data->previousRoutePoint = data->routePoint;
            NEXT_RANDOM2();
            data->routePoint =
                g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                    .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
        }
    } else if (data->timer == 0) {
        data->status &= ~MANDOMANTAL_AVOIDING_WALL;
    } else {
        data->timer--;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, GetHeadingTo(&goal, &self->position.coordinates), 8);
    if (IsPlayerStandingOnEntity(self) != 0) {
        self->position.components.y.parts.units -= 2;
        if (self->position.components.y.parts.units < -768) {
            self->position.components.y.parts.units = -768;
        }
    } else {
        self->position.components.y.parts.units += 2;
        if (self->position.components.y.parts.units > -384) {
            self->position.components.y.parts.units = -384;
        }
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    if (turnLeft > 16) {
        self->rotation.roll -= 2;
        if (self->rotation.roll < -ANGLE_45) {
            self->rotation.roll = -ANGLE_45;
        }
    } else if (turnLeft < -16) {
        self->rotation.roll += 2;
        if (self->rotation.roll > ANGLE_45) {
            self->rotation.roll = ANGLE_45;
        }
    } else {
        currentRoll = self->rotation.roll;
        if (currentRoll < -4) {
            self->rotation.roll = currentRoll + 2;
        } else if (currentRoll > 4) {
            self->rotation.roll = currentRoll - 2;
        } else {
            self->rotation.roll = 0;
        }
    }
    if ((data->status & MANDOMANTAL_IGNORES_HITS) == 0 && Mandomantal_TakeChipDamage(self) < 0) {
        self->step = 1;
        self->life = self->maxLife;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((uint16_t)(self->position.components.x.parts.units - (goal.x.parts.units - 64)) < 128 &&
        (uint16_t)(self->position.components.z.parts.units - (goal.z.parts.units - 64)) < 128) {
        data->previousRoutePoint = data->routePoint;
        NEXT_RANDOM2();
        data->routePoint =
            g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
    }
}
