#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_drache_ace_hover_spots.h"
#include "glyde_drache_attack_timer.h"
#include "glyde_drache_defeat.h"
#include "glyde_drache_drops.h"
#include "glyde_drache_nino_states.h"
#include "glyde_drache_scene_motion.h"
#include "glyde_drache_state1.h"
#include "glyde_drache_variant3.h"
#include "glyde_drache_variant_flight.h"
#include "glyde_drache_vertical_speed.h"
#include "glyde_drache_wandering.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "main_resource_bits.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

int16_t g_glydeDracheAceCruisePitches[8] = { 0, 16, 32, 0, 0, -16, -32, 0 };

uint8_t g_glydeDracheAceStraightTimes[16] = { 30, 10, 30, 45, 30, 30, 30, 45, 30, 30, 30, 45, 10, 30, 30, 45 };

uint8_t g_glydeDracheAceFiringTimes[16] = { 60, 90, 60, 75, 60, 75, 60, 90, 60, 75, 60, 90, 60, 75, 60, 90 };

extern ModelFunc g_glydeDracheAceVariant2States[];

uint8_t g_wanderingDracheCruiseTimes[16] = { 40, 50, 40, 30, 40, 30, 40, 50, 40, 30, 40, 50, 40, 30, 40, 50 };

uint8_t g_wanderingDracheStraightTimes[16] = { 30, 60, 30, 40, 50, 70, 40, 40, 40, 30, 50, 70, 50, 60, 40, 60 };

/* 0x801027F8 */
CollisionShape g_glydeDracheAceVariant3CollisionShape = { -104, 104, -184, 224, -250, 250 };

/* 0x800F556C */
void StartPendulumSwing(Model *self)
{
    self->rotation.roll >>= 2;
    self->pitchAcceleration = 1024;
    if (((uint16_t)self->rotation.roll & 0xfff) < 2048) {
        self->acceleration.x = 1024;
        return;
    }
    self->acceleration.x = -1024;
}

/* 0x800F1C90 */
void GlydeDracheAce_Cruise(Model *self)
{
    GlydeDracheData *data;
    int distance;
    int heightGap;
    uint8_t timer;
    short pitch;
    int headingToTarget;
    EntityPosition target;
    Player *player;
    data = GLYDE_DRACHE_DATA(self);
    player = &g_player;
    target = player->position.coordinates;
    /* The original passes the player record here, not its position. */
    distance = GetDistanceXZ(&self->position.coordinates, (EntityPosition *)player);
    switch (self->phase) {
        case 0:
            data->status = 0;
            data->climb = 48;
            data->moveFlags = (data->moveFlags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->legTimer = 240;
            data->moveFlags &= ~8;
            NEXT_RANDOM2();
            pitch = g_glydeDracheAceCruisePitches[g_randomSeed & 7];
            self->travelHeadingData.flightPitch = pitch;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            if (self->variant != 3) {
                headingToTarget = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, headingToTarget) + 640) < 1280 &&
                    distance <= 3000 && (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) == 0) {
                    NEXT_RANDOM2();
                    data->legTimer = g_glydeDracheAceFiringTimes[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 3);
                    PlaySoundAt(SOUND_GLYDE_DRACHE_ACE_ATTACK, &self->position.coordinates);
                }
            }
            break;
        case 3:
            timer = data->legTimer;
            if ((timer & 1) == 0) {
                if ((timer & 3) != 0) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            if (--data->legTimer == 0 || (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
        case 4:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheAceStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 5);
            data->moveFlags |= 8;
        case 5:
            if (--data->legTimer == 0 || (data->moveFlags & 8) == 0) {
                ENTITY_START_PHASE(self, 1);
                data->moveFlags &= ~8;
            } else {
                data->moveFlags |= 8;
            }
            break;
        case 6:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheAceStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 7);
        case 7:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
    }
    if ((data->moveFlags & 8) != 0) {
        DecayTurnSpeed(self, 24);
    } else if (GlydeDracheAce_TurnTowardTarget(self, &target, 576, 24) == 0) {
        DecayTurnSpeed(self, 24);
    }
    if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 1024) != 0) {
        self->velocity.z = -1024;
    }
    heightGap = self->position.components.y.parts.units - self->mapCollision;
    self->velocity.y = 0;
    if (heightGap > 0) {
        self->velocity.y = -256;
    }
    if (heightGap < 0) {
        self->velocity.y = 256;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (heightGap != 0 && (heightGap ^ (self->position.components.y.parts.units - (int)self->mapCollision)) < 0) {
        self->position.components.y.parts.units = self->mapCollision;
    }
    if (data->waitTimerData.waitTimer == 0 && distance > 700) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if (self->variant == 3) {
        GlydeDracheAce_DropBombBurstNearPlayer(self, data);
    }
}

/* 0x800F3F9C */
void GlydeDrache_FlyAwayWhenSignaled(Model *self)
{
    if ((signed char)self->spawn.settings.spawnSetting & 0x80) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F523C */
int TurnTowardTargetSmoothly(Model *self, const EntityPosition *target, int limit, int step)
{
    int delta = ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(target, &self->position.coordinates));
    if ((unsigned)(delta * 16 + limit) <= (unsigned)(limit * 2)) {
        return 0;
    }
    self->turnAcceleration = 0;
    if (delta < 0) {
        self->turnAcceleration = -step;
    }
    if (delta > 0) {
        self->turnAcceleration = step;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    self->turnSpeed += self->turnAcceleration;
    if (self->turnSpeed > limit) {
        self->turnSpeed = limit;
    }
    if (self->turnSpeed < -limit) {
        self->turnSpeed = -limit;
    }
    return delta;
}

/* 0x800F0C50 */
int GlydeDrache_ApplyDamage(Model *self)
{
    int result = 0;
    uint32_t hit = GLYDE_DRACHE_DATA(self)->hit.flags;
    int damage = hit & HIT_DAMAGE;
    if (damage && (hit & (HIT_ATTACK | HIT_FROM_PLAYER))) {
        self->tint = ENTITY_TINT_FLASH;
        if (damage < ((int16_t)self->maxLife >> 2) && !(hit & HIT_HEAVY)) {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        } else {
            result = 1;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage)) {
            result = 2;
        }
    }
    return result;
}

/* The destination's fractional parts are whatever was left on the stack. */
/* 0x800F7D18 */
void GlydeDracheAce_Variant3_DefeatSequence(Model *self)
{
    EntityBody *spawned;
    Model *model;
    EntityPosition destination;
    int result;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    switch (self->step) {
        case 0:
            data->status = 0x1c;
            CountEnemyDefeat();
            if (self->turnSpeed > 0) {
                self->turnAcceleration = 128;
            } else {
                *(int16_t *)&self->turnAcceleration = -128;
            }
            if (self->rotation.roll > 0) {
                self->pitchSpeed = 64;
            } else {
                *(int16_t *)&self->pitchSpeed = -64;
            }
            self->velocity.y = 0;
            self->travelHeadingData.travelHeading = self->rotation.heading;
            self->acceleration.y = 4;
            data->legTimer = 90;
            self->step = 1;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
            if (((signed char)self->airborne & 0x80) == 0) {
                g_dracheAceTakenSpotCount--;
                g_dracheAceTakenSpots &= ~(1 << (signed char)self->airborne);
            }
            if (g_currentStage == 0x30 && --g_glydesBaseDracheAceCount == 0) {
                spawned = CreateActor();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->spawnFlags |= 2;
                    spawned->type = 0x2d;
                    spawned->subtype = 0;
                    spawned->variant = 1;
                    spawned->position = self->position;
                    spawned->spawn.settings.spawnSetting = 3;
                    destination.x.parts.units = 0;
                    destination.y.parts.units = self->position.components.y.parts.units;
                    destination.z.parts.units = 1280;
                    spawned->rotation.pitch = 0;
                    spawned->rotation.heading = GetHeadingTo(&destination, &self->position.coordinates);
                    spawned->rotation.roll = 0;
                    result = GetDistanceXZ(&destination, &self->position.coordinates);
                    spawned->velocity.x = 0;
                    spawned->velocity.y = -256;
                    result /= 3;
                    spawned->velocity.z = -result;
                }
                SetGameFlag(FLAG_GLYDES_BASE_CARD_KEY_1_DROPPED);
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x42;
                    model->subtype = 0;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position = self->position;
                    model->spawn.settings.spawnSetting = 0;
                    destination.x.parts.units = 0;
                    destination.y.parts.units = self->position.components.y.parts.units;
                    destination.z.parts.units = 1280;
                    result = GetDistanceXZ(&destination, &self->position.coordinates);
                    model->velocity.x = 0;
                    model->velocity.y = -256;
                    result /= 3;
                    model->velocity.z = -result;
                    COPY_FACING(model->rotation, spawned->rotation);
                }
            }
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 512) {
                self->velocity.y = 512;
            }
            self->turnSpeed += self->turnAcceleration;
            self->rotation.heading += self->turnSpeed >> 4;
            if (self->turnSpeed > 2048) {
                self->turnSpeed = 2048;
            }
            if (self->turnSpeed < -2048) {
                self->turnSpeed = -2048;
            }
            if ((uint16_t)(self->rotation.roll + ANGLE_45) < ANGLE_90) {
                self->rotation.roll += self->pitchSpeed;
            }
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0,
                                  self->velocity.y, self->velocity.z);
            result = TestEntityMapCollision((EntityBody *)self);
            if (result < 0) {
                QueueMapPieceHit(result, 0xff);
                result = MoveEntityWithMapCollision((struct EntityBody *)self);
                if (result < 0) {
                    self->position.coordinates = self->previousPosition;
                }
                if (result & 0xf00) {
                    self->velocity.z = 0;
                }
                if (result & 0x3000) {
                    self->velocity.y = 0;
                }
                if ((uint16_t)(self->rotation.roll + 256) > ANGLE_45) {
                    self->step = 2;
                }
            }
            if (--data->legTimer == 0) {
                self->step = 2;
            }
            break;
        case 2:
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 7;
                model->spawnFlags |= 2;
                model->subtype = 0;
                model->variant = 0;
                model->position = self->position;
                model->spawn.values.spawnValue = 0xc0;
                model->spawn.values.spawnValue2 = 4;
            }
            DropPickups(&self->position.coordinates, g_entityVariantStats[self->type]->dropTable);
            RemoveModel(self);
            return;
    }
    if ((data->legTimer & 1) == 0) {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 3;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = self->position.components.x.parts.units;
            model->position.components.y.parts.units = self->position.components.y.parts.units;
            model->position.components.z.parts.units = self->position.components.z.parts.units;
            model->spawn.settings.spawnSetting = 0;
            model->spawn.settings.spawnSetting2 = 0;
            model->spawn.values.spawnValue2 = 4;
        }
    }
    if (data->legTimer < 75) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
}

/* 0x800F19DC */
void GlydeDracheAce_Init(Model *self)
{
    EntityStats *stats;
    int life;
    uint8_t variant;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    variant = 1;
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    stats = g_entityVariantStats[self->type];
    life = stats[1].life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheAceCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->mapCollision = self->position.components.y.parts.units;
    self->spawn.settings.spawnSetting4 = 0;
    self->moveHeading = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    GLYDE_DRACHE_DATA(self)->waitTimerData.waitTimer = 600;
    ENTITY_START_STATE(self, 1);
    if (self->variant != 3) {
        ShowTopLifeGauge((struct EntityBody *)self, 2, 3, 0xffa020);
    }
}

/* 0x800F6BFC */
void GlydeDracheAce_Variant3_WanderAndWatchPlayer(Model *self)
{
    EntityPosition target;
    GlydeDracheData *data;
    int value;
    data = GLYDE_DRACHE_DATA(self);
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            data->moveFlags = (data->moveFlags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            NEXT_RANDOM2();
            data->legTimer = g_wanderingDracheCruiseTimes[g_randomSeed & 0xf];
            NEXT_RANDOM2();
            data->waitTimerData.turning.turnLimit = g_wanderingDracheTurnLimits[g_randomSeed & 7].limit;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            value = self->spawn.settings.spawnSetting & 0xf;
            if (value == 0 || value == 2) {
                /* The original passes the player record here, not its position. */
                value = GetDistanceXZ(&self->position.coordinates, (EntityPosition *)&g_player);
                if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&g_player.position.coordinates,
                                                                                         &self->position.coordinates)) +
                               ANGLE_45) < ANGLE_90 &&
                    value <= 3000) {
                    NEXT_RANDOM2();
                    data->legTimer = g_glydeDracheFiringTimes[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 3);
                    PlaySoundAt(SOUND_GLYDE_DRACHE_ATTACK, &self->position.coordinates);
                }
            }
            break;
        case 3:
            if ((data->legTimer & 3) == 0) {
                if (data->legTimer & 7) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 6);
            }
            break;
        case 4:
            NEXT_RANDOM2();
            data->legTimer = g_wanderingDracheStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 5);
            data->moveFlags |= 8;
        case 5:
            if (--data->legTimer == 0 || (data->moveFlags & 8) == 0) {
                ENTITY_START_PHASE(self, 1);
                data->moveFlags &= ~8;
            } else {
                data->moveFlags |= 8;
            }
            break;
        case 6:
            NEXT_RANDOM2();
            data->legTimer = g_wanderingDracheCruiseTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 7);
        case 7:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
    }
    if (data->moveFlags & 8) {
        DecayTurnSpeed(self, 24);
    } else if (TurnTowardTargetSmoothly(self, &target, (signed char)data->waitTimerData.turning.turnLimit + 768, 24) ==
               0) {
        DecayTurnSpeed(self, 24);
    }
    if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 640) != 0) {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if ((data->moveFlags & 8) && (data->wallHits & 6)) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        data->waitTimerData.turning.turnLimit = data->wallHits;
    }
    GlydeDrache_AimAndFire(self, data);
    GlydeDrache_FlyAwayWhenSignaled(self);
}

/* 0x800F2888 */
void GlydeDracheAce_RetreatSmoking(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    uint32_t result;
    short *forwardSpeed;
    Model *spawned;
    uint32_t heightError;
    if (self->step == 0) {
        self->step = 1;
        StartPendulumSwing(self);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (result != 0) {
        self->velocity.z = -1024;
    }
    self->velocity.y = 0;
    heightError = self->position.components.y.parts.units - self->mapCollision;
    if ((int)heightError > 0) {
        self->velocity.y = -256;
    }
    if ((int)heightError < 0) {
        self->velocity.y = 256;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    if (heightError != 0 && (int)(heightError ^ (self->position.components.y.parts.units - self->mapCollision)) < 0) {
        self->position.components.y.parts.units = self->mapCollision;
    }
    data->status |= GLYDE_DRACHE_NO_BANKING;
    result = UpdatePendulumSwing(self);
    if (result != 0) {
        data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
        data->status &= ~GLYDE_DRACHE_NO_BANKING;
        SetGameFlag((uint16_t)self->spawn.values.spawnValue);
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_CheckMapCollision(self);
    if ((data->legTimer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
}

/* 0x800F49BC */
void GlydeDracheAce_Fight(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int hitResult;
    hitResult = GlydeDracheAce_TakeDamage(self);
    switch (hitResult) {
        case 1:
            if ((data->status & 4) == 0 && (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            if (self->variant == 0 || self->variant == 3) {
                ENTITY_START_STATE(self, 2);
                GlydeDrache_Destroy(self);
                return;
            }
            ENTITY_START_STATE(self, 3);
            GlydeDracheAce_RetreatSmoking(self);
            return;
    }
    g_glydeDracheAceFightSteps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        hitResult = UpdatePendulumSwing(self);
        if (hitResult != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_CheckMapCollision(self);
    if (data->waitTimerData.waitTimer != 0) {
        data->waitTimerData.waitTimer--;
    }
    if (self->moveHeading != 0) {
        self->moveHeading--;
    }
}

/* 0x800F9564 */
void GlydeDracheAce_Variant2_StartDescent(Model *self)
{
    self->step++;
    self->velocity.x = 0;
    self->velocity.y = 720;
    self->velocity.z = 0;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->position.components.y.value = -0x1b00000;
        self->step++;
        self->velocity.x = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->acceleration.y = -6;
    }
}

/* 0x800F92BC */
void UpdateGlydeDracheAce_Variant2(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->tint = ENTITY_TINT_NORMAL;
    self->wasOnEntity = self->onEntity;
    g_glydeDracheAceVariant2States[self->state](self);
}

/* 0x800F3998 */
void GlydeDrache_DefensePlatform_TurnFromWall(Model *self)
{
    GlydeDracheData *data;
    int sideAngle;
    EntityPosition target;
    ResidualVector ahead;
    data = GLYDE_DRACHE_DATA(self);
    data->moveFlags |= 1;
    if (self->phase == 0) {
        data->status = 0x20;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -64;
        data->legTimer = 24;
        ENTITY_START_PHASE(self, 1);
    }
    sideAngle = -ANGLE_135;
    if (data->waitTimerData.turning.turnLimit & 4) {
        sideAngle = ANGLE_135;
    }
    ahead = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + sideAngle), 1024);
    target.x.parts.units = self->position.components.x.parts.units + ahead.x;
    target.y.parts.units = self->position.components.y.parts.units;
    target.z.parts.units = self->position.components.z.parts.units + ahead.z;
    if (TurnTowardTargetSmoothly(self, &target, 1024, 32) == 0) {
        DecayTurnSpeed(self, 32);
    }
    if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 64) != 0) {
        self->velocity.z = -64;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (--data->legTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    GlydeDrache_AimAndFire(self, data);
    GlydeDrache_FlyAwayWhenSignaled(self);
}

/* 0x800ED7DC */
void GlydeDracheAce_RuminoaCity_StartFlight(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    data->status = 0;
    data->moveFlags = (data->moveFlags | 3) & 0xd7;
    switch (self->variant) {
        case 0:
            data->waitTimerData.waitTimer = 0;
            DRACHE_SCENE_MOTION(self).velocityXY = 0;
            self->velocity.z = -256;
            DRACHE_SCENE_MOTION(self).accelerationXY = 0;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            GlydeDracheAce_RuminoaCity_MoveForward(self);
            break;
        case 1:
            data->waitTimerData.waitTimer = 256;
            DRACHE_SCENE_MOTION(self).velocityXY = 0;
            self->velocity.z = -256;
            DRACHE_SCENE_MOTION(self).accelerationXY = 0;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            GlydeDracheAce_RuminoaCity_FollowSceneCues(self);
            break;
    }
}

/* 0x800EF324 */
void UpdateGlydeDrache_NinoRoof(Model *self)
{
    GlydeDracheData *data;
    EntityStats *stats = g_entityVariantStats[self->type];
    ShortVector hitCenter;
    unsigned flags;
    uint32_t noLockOn;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    data = GLYDE_DRACHE_DATA(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeDracheNinoRoofStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        flags = data->status;
        if (flags & 1) {
            GlydeDrache_FireShotAtPlayer(self, 0, 128);
        }
        if (flags & 2) {
            GlydeDrache_FireShotAtPlayer(self, 1, 128);
        }
        data->status &= ~3;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units;
        hitCenter.z = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        noLockOn = ((data->status & GLYDE_DRACHE_NO_LOCK_ON) || (signed char)self->spawn.settings.spawnSetting2 != 0)
                       ? HIT_NO_LOCK_ON
                       : 0;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY | noLockOn | (stats->hitStrength << 9) | 0x32,
                     stats->contactDamage | HIT_BODY);
        AddShadow((EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800F6930 */
void GlydeDracheAce_Variant3_Init(Model *self)
{
    EntityStats *stats;
    unsigned life;
    uint8_t setting;
    EntityPosition target;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    setting = self->spawn.settings.spawnSetting;
    self->collisionShape = &g_glydeDracheAceVariant3CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = -1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    if ((setting & 0xf) == 0) {
        Player *player = &g_player;
        self->travelHeadingData.targetX = player->position.components.x.parts.units;
        self->targetZData.targetZ = player->position.components.z.parts.units;
    }
    target.x.value = (int32_t)self->travelHeadingData.targetX << 16;
    target.z.value = (int32_t)self->targetZData.targetZ << 16;
    self->spawn.settings.spawnSetting4 = (uint32_t)GetHeadingTo(&target, &self->position.coordinates) >> 4;
    self->mapCollision = self->position.components.y.parts.units + 1200;
    ZeroWordRange(&self->data, &self->data.words[3]);
    *(volatile uint32_t *)(&self->state) = 1;
    self->step = 6;
}

/* 0x800F6794 */
void UpdateGlydeDracheAce_Variant3(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned flags;
    EntityStats *stats = g_entityVariantStats[self->type];
    uint32_t noLockOn;
    ShortVector hitCenter;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheAceVariant3States[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        flags = data->status;
        if (flags & 1) {
            GlydeDrache_FireShotAtPlayer(self, 0, 96);
        }
        if (flags & 2) {
            GlydeDrache_FireShotAtPlayer(self, 1, 96);
        }
        data->status &= ~3;
        hitCenter.x = self->position.coordinates.x.parts.units;
        hitCenter.y = self->position.coordinates.y.parts.units;
        hitCenter.z = self->position.coordinates.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        noLockOn = ((data->status & GLYDE_DRACHE_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                         (stats->hitStrength << 9) | 0x32,
                     stats->contactDamage | HIT_BODY);
    }
}

/* 0x800F7050 */
void GlydeDracheAce_Variant3_VeerAside(Model *self)
{
    GlydeDracheData *data;
    int side;
    EntityPosition target;
    ResidualVector offset;
    data = GLYDE_DRACHE_DATA(self);
    data->moveFlags |= 1;
    if (self->phase == 0) {
        data->status = 0x20;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -64;
        data->legTimer = 16;
        ENTITY_START_PHASE(self, 1);
    }
    side = -1536;
    if (data->waitTimerData.turning.turnLimit & 4) {
        side = 1536;
    }
    offset = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + side), 1024);
    target.x.parts.units = self->position.components.x.parts.units + offset.x;
    target.y.parts.units = self->position.components.y.parts.units;
    target.z.parts.units = self->position.components.z.parts.units + offset.z;
    if (TurnTowardTargetSmoothly(self, &target, 1536, 48) == 0) {
        DecayTurnSpeed(self, 48);
    }
    if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 48) != 0) {
        self->velocity.z = -48;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (--data->legTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    GlydeDrache_AimAndFire(self, data);
    GlydeDrache_FlyAwayWhenSignaled(self);
}

/* 0x800F71B4 */
void GlydeDracheAce_Variant3_DescendAndDropBirdbots(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition target = {0}; /* original stack */
    ResidualVector ahead;
    uint32_t headingOffset;
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    switch (self->phase) {
        case 0:
            data->status = 0;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
            self->acceleration.z = -64;
            self->spawn.settings.spawnSetting = 1;
            headingOffset = (NEXT_RANDOM2() & 0x20) + (uint16_t)-16;
            ahead = MakeHeadingVectorXZ((short)(headingOffset + self->rotation.heading), 512);
            self->travelHeadingData.targetX = self->position.components.x.parts.units + ahead.x;
            self->targetZData.targetZ = self->position.components.z.parts.units + ahead.z;
            target.x.parts.units = self->travelHeadingData.targetX;
            target.z.parts.units = self->targetZData.targetZ;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 64;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            GlydeDrache_HoverAroundHeight(self, 350);
            if ((data->moveFlags & 4) == 0) {
                self->velocity.y = 0;
                if ((self->variant & 0xf0) == 0x10) {
                    ENTITY_START_PHASE(self, 3);
                } else {
                    ENTITY_START_PHASE(self, 4);
                }
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                PilotSetup *drop;
                unsigned flag;
                unsigned slot;
                Actor *birdbot;
                drop = &g_glydeDracheAceBirdbotDrops[(signed char)self->spawn.settings.spawnSetting3];
                slot = drop->stageFlag;
                flag = slot + ((signed char)self->spawn.settings.spawnSetting2 - 1);
                if (slot != 0) {
                    if (IsStageFlagSet(flag) != 0 && (birdbot = GlydeDrache_SpawnBirdbotPilotBehind(self, 1)) != 0) {
                        birdbot->spawn.settings.spawnSetting = drop->spawnSetting;
                        birdbot->spawn.settings.spawnSetting2 = drop->spawnSetting2;
                        birdbot->spawn.settings.spawnSetting4 = flag;
                        birdbot->headPitchData.targetX = drop->x;
                        birdbot->headTurnData.targetZ = drop->z;
                        TrackCountingSpawn(birdbot, flag);
                        ClearStageFlag(flag);
                    }
                } else {
                    birdbot = GlydeDrache_SpawnBirdbotPilotBehind(self, 1);
                    if (birdbot != 0) {
                        birdbot->spawn.settings.spawnSetting = drop->spawnSetting;
                        birdbot->spawn.settings.spawnSetting2 = drop->spawnSetting2;
                        birdbot->spawn.settings.spawnSetting4 = 0;
                        birdbot->headPitchData.targetX = drop->x;
                        birdbot->headTurnData.targetZ = drop->z;
                    }
                }
                data->legTimer = 45;
                self->subPhase = 1;
            } else {
                if (--data->legTimer == 0) {
                    signed char remaining = --self->spawn.settings.spawnSetting2;
                    if (remaining == 0) {
                        ENTITY_START_PHASE(self, 4);
                    } else {
                        self->subPhase = 0;
                    }
                }
            }
            OscillateVerticalSpeed(self);
            break;
        case 4:
            GlydeDrache_HoverAroundHeight(self, 1200);
            if ((data->moveFlags & 4) == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    GlydeDrache_TurnTowardPoint(self, &target, 96, 4);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F74FC */
void GlydeDracheAce_Variant3_FlyAway(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    short *forwardSpeed;
    int result;
    int distance;
    EntityPosition target = {0}; /* original stack */
    ResidualVector kick;
    if (self->phase == 0) {
        self->spawn.settings.spawnSetting = 1;
        kick = MakeHeadingVectorXZ((short)((signed char)self->spawn.settings.spawnSetting4 << 4), -28672);
        self->travelHeadingData.targetX += kick.x;
        self->targetZData.targetZ += kick.z;
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    result = TurnTowardTargetSmoothly(self, &target, 768, 24);
    if (result == 0) {
        DecayTurnSpeed(self, 24);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1280);
    if (result != 0) {
        *forwardSpeed = -1280;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance > (int)((uint32_t)g_drawDistance * 4)) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
    if (distance > 14336) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F252C */
void GlydeDracheAce_DoNothing(Model *self)
{
}

/* 0x800F2534 */
void GlydeDracheAce_DoNothing2(Model *self)
{
}

/* 0x800F253C */
void GlydeDracheAce_DoNothing3(Model *self)
{
}

/* 0x800F1C48 */
void GlydeDracheAce_StartCruise(Model *self)
{
    GLYDE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    GlydeDracheAce_Cruise(self);
}
