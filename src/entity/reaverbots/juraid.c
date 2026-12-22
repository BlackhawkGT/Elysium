#include "actor_damage_data.h"
#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_pool_allocation_views.h"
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
#include "hit_record.h"
#include "juraid.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

/* 0x800F54C8, 0x800FB260, 0x800FB7E0, 0x800FE074, 0x800FE098 */
uint8_t g_juraidLandingAnimations[20] = {
    2, 1, 2, 2, 4, 4, 4, 0, 0, 0, 0, 0, 2, 2, 2, 4, 4, 0, 0, 0,
};

extern ActorFunc g_juraidPatrolPhases[];

/* 0x800E7F20 */
void Juraid_SwingAround(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    self->rotation.heading += self->turnSpeed;
    data->goalHeading--;
    if (data->goalHeading <= 0) {
        ENTITY_START_PHASE(self, 2);
        self->spawn.settings.spawnSetting4 = 0;
    }
    data->spawnDust = 1;
}

/* 0x800E8CDC */
void Juraid_BreakApartWhenHit(Actor *self)
{
    g_juraidBreakApartPhases[self->phase](self);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
}

/* 0x800E8D3C */
void Juraid_StopAndPlayAnimation7(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    self->animation = 7;
    self->rotation.pitch = 0;
    data->turnsToDirection = 0;
    data->hitInterrupts = 0;
    data->dropsOffLedges = 0;
    if ((signed char)self->airborne == 0) {
        ENTITY_START_PHASE(self, 1);
        return;
    }
    ENTITY_START_PHASE(self, 2);
    Juraid_FallToGround(self);
}

/* 0x800E8D94 */
void Juraid_WaitForAnimationEnd(Actor *self)
{
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        ENTITY_START_PHASE(self, 3);
    }
}

/* 0x800E8FCC */
void Juraid_StayBrokenUntilDefeated(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 11;
        data->turnsToDirection = 0;
        data->hitInterrupts = 0;
        data->dropsOffLedges = 0;
    }
    data->attackSphere = 1;
    if (self->life < 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800E901C */
void Juraid_RunDefeatSequence(Actor *self)
{
    int step;
    step = self->step;
    self->tint = ENTITY_TINT_NORMAL;
    g_juraidDefeatSteps[(uint32_t)step](self);
    Juraid_MoveWithCollision(self);
}

/* 0x800E9684 */
int Juraid_GetHeadingForDirection(int collision)
{
    /* The collision result stores the wall direction in bits 8 through 11. */
    return (uint32_t)(uint8_t)g_juraidWallHeadings[(collision & COLLISION_WALL) >> 8] << 4;
}

/* 0x800E9070 */
void Juraid_StartDefeat(Actor *self)
{
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    self->animation = 9;
    JURAID_DATA(self)->goalHeading = 10;
    CountEnemyDefeat();
}

/* 0x800E7A58 */
void Juraid_ChasePlayer(Actor *self)
{
    int distance;
    g_juraidChasePhases[self->phase](self);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance < 1200) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if (15000 < distance) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8210 */
void Juraid_TurnToDirection(Actor *self)
{
    g_juraidTurnToDirectionPhases[self->phase](self);
    ApproachMagnitude(&self->velocity.z, self->acceleration.z, 1024);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)(short)self->velocity.z);
}

/* 0x800E8DB4 */
void Juraid_FallToGround(Actor *self)
{
    uint8_t subPhase;
    subPhase = self->subPhase;
    switch (subPhase) {
        case 0:
            self->velocity.y += 64;
            if (512 < self->velocity.y) {
                self->subPhase = 1;
            }
        case 1:
            if (self->airborne == 0) {
                self->subPhase = 2;
                self->velocity.y = 0;
                PlaySoundAt(SOUND_JURAID_LAND, &self->position.coordinates);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            ENTITY_START_PHASE(self, 3);
            return;
    }
}

/* 0x800E83F4 */
void Juraid_SkidToDirection(Actor *self)
{
    self->moveHeading += self->turnSpeed;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.heading = self->moveHeading;
        self->animation = 1;
    }
}

/* 0x800E7824 */
void Juraid_SkidTowardPlayer(Actor *self)
{
    uint8_t subPhase;
    int angleDelta;
    JuraidData *data = (JuraidData *)&self->data;
    subPhase = self->subPhase;
    switch (subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 2;
            angleDelta = ShortestAngleDelta12((int)self->rotation.heading, (int)data->goalHeading);
            self->turnSpeed = (short)(angleDelta + 0x1000 >> 5);
            self->acceleration.z = -8;
            data->timer = 32;
            data->alerted = 0;
            if ((uint16_t)data->hasChildUnits == 0) {
                Juraid_SpawnChildUnits(self);
            }
            PlaySoundAt(SOUND_JURAID_SKID, &self->position.coordinates);
        case 1:
            self->rotation.heading += self->turnSpeed;
            self->moveHeading = self->moveHeading + (self->turnSpeed >> 1);
            data->timer--;
            if (data->timer == 0) {
                self->subPhase = 2;
                self->animation++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
    }
    DecelerateToSpeedXZ(self, 256);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
}

/* 0x800E9610 */
uint32_t Juraid_CheckTurnToDirection(Actor *self, int16_t *targetHeading)
{
    int directionHeading;
    int angleDelta;
    if (JURAID_DATA(self)->direction != 0) {
        directionHeading = Juraid_GetHeadingForDirection(JURAID_DATA(self)->direction);
        angleDelta = ShortestAngleDelta12((int)self->rotation.heading, directionHeading);
        if (angleDelta + 992U <= 1984) {
            *targetHeading = (short)directionHeading;
            return 1;
        }
        return 0xffffffff;
    }
    return 0;
}

/* 0x800E8378 */
void Juraid_PivotToDirection(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    if (self->subPhase == 0) {
        self->rotation.heading += self->turnSpeed;
        data->timer--;
        if (data->timer == 0) {
            self->subPhase = 1;
            self->animation++;
        }
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    self->moveHeading = self->rotation.heading;
}

/* 0x800E7998 */
void Juraid_LeapForward(Actor *self)
{
    int reachedSpeed;
    JuraidData *data = JURAID_DATA(self);
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 1;
        self->velocity.z = 0;
        self->acceleration.z = -48;
        self->rotation.pitch = -160;
        self->moveHeading = self->rotation.heading;
    }
    reachedSpeed = AccelerateToSpeedXZ((EntityBody *)self, 1024);
    if (reachedSpeed != 0) {
        self->airborne = 1;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        self->rotation.pitch = 0;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
}

/* 0x800E8E78 */
void Juraid_BreakApart(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 8;
            Juraid_RemoveChildUnits(self);
            break;
        case 1:
            if ((self->animationEvents & 1) != 0) {
                PlaySoundAt(SOUND_JURAID_BREAK_APART, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->subPhase = 2;
            }
            break;
        case 2:
            self->subPhase = 3;
            self->animation = 9;
        case 3:
            self->velocity.z += 32;
            if ((data->direction != 0) || (0 <= self->velocity.z)) {
                if (self->life >= 0) {
                    self->subPhase = 4;
                    self->animation = 10;
                    self->velocity.z = 0;
                } else {
                    ENTITY_START_STATE(self, 2);
                }
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
            }
    }
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
}

/* 0x800E8434 */
void Juraid_SpinAttack(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int turnResult;
    if (self->phase < 3) {
        turnResult = Juraid_CheckTurnToDirection(self, &data->goalHeading);
        if (turnResult != 0) {
            ENTITY_START_PHASE(self, 4);
        }
    }
    g_juraidSpinAttackPhases[self->phase](self);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
    data->attackSphere = self->animationEvents & 1;
}

/* 0x800E96A4 */
int Juraid_TakeDamage(Actor *self)
{
    ActorDamageData *data;
    uint32_t hit;
    int damage;
    int hitResult;
    int amount;

    damage = 0;
    hitResult = damage;
    data = (ActorDamageData *)&self->data;
    hit = data->hits[0].flags;
    amount = hit & HIT_DAMAGE;
    if (amount != 0 && (hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0)
        damage = amount;
    hit = data->hits[1].flags;
    amount = hit & HIT_DAMAGE;
    if (amount != 0 && (hit & (HIT_HEAVY | HIT_KNOCKDOWN)) != 0) {
        damage += amount;
        if (amount >= 32) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            hitResult = 1;
        }
    }
    if (AddEntityLife(self, -damage) != 0)
        hitResult = 2;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (data->hitStatus != 0)
            data->hitStatus |= 0x80;
    }
    return hitResult;
}

/* 0x800E7610 */
void Juraid_RunStep(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int result;
    if (data->turnsToDirection != 0) {
        result = Juraid_CheckTurnToDirection(self, &data->goalHeading);
        if (0 < result) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (0 <= self->life) {
        result = Juraid_TakeDamage(self);
        if ((result != 0) && (data->hitInterrupts != 0)) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_juraidSteps[self->step](self);
    result = Juraid_MoveWithCollision(self);
    if (result != 0) {
        self->airborne = 1;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E7D90 */
void Juraid_TurnAround(Actor *self)
{
    int turnResult;
    if (3 > self->phase) {
        turnResult = Juraid_CheckTurnToDirection(self, &JURAID_DATA(self)->goalHeading);
        switch (turnResult) {
            case 1:
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                break;
            case -1:
                ENTITY_START_PHASE(self, 4);
                break;
        }
    }
    g_juraidTurnAroundPhases[self->phase](self);
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
}

/* 0x800E84D4 */
void Juraid_StartSpinAttack(Actor *self)
{
    int angleDelta;
    uint32_t heading;
    JuraidData *data = JURAID_DATA(self);
    ENTITY_START_PHASE(self, 1);
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleDelta = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
    if (angleDelta > 0) {
        self->animation = 13;
    } else {
        self->animation = 16;
    }
    self->turnSpeed = (short)angleDelta;
    if (angleDelta + 64U < 128) {
        if (angleDelta > 0) {
            self->animation = 16;
            self->rotation.heading -= 96;
        } else {
            self->animation = 13;
            self->rotation.heading += 96;
        }
    }
    self->acceleration.z = -8;
    data->timer = 8;
    self->moveHeading = self->rotation.heading;
    data->turnsToDirection = 0;
    data->hitInterrupts = 1;
    data->dropsOffLedges = 1;
    Juraid_BrakeBeforeSpin(self);
}

/* 0x800E73E8 */
void UpdateJuraid(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_juraidStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if (((signed char)self->animationEvents & 0x80) != 0 && (signed char)self->airborne == 0) {
            PlaySoundAt(SOUND_JURAID_STEP, &self->position.coordinates);
        }
        if ((self->animationEvents & 0x40) != 0) {
            PlaySoundAt(0xcd, &self->position.coordinates);
        }
        AddShadow((struct EntityBody *)self, 192, 128, 0);
        Juraid_SetHitSpheres(self);
        if (data->spawnDust != 0) {
            Juraid_SpawnDustAlongPart(self);
            data->spawnDust = 0;
        }
    }
}

/* 0x800E7558 */
void Juraid_Init(Actor *self)
{
    int life;
    uint32_t result;
    result = AttachEntityModelVariant(self, &self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 1;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->collisionShape = &g_juraidCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->velocity.z = -512;
    self->spawn.settings.spawnSetting3 = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E8B68 */
void Juraid_StopAndTurnAway(Actor *self)
{
    char phase;
    uint16_t heading;
    uint16_t velocity;
    JuraidData *data = (JuraidData *)&self->data;
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            self->animation = 2;
            ENTITY_START_PHASE(self, 1);
            NEXT_RANDOM2();
            self->turnSpeed = (short)(g_juraidSpinAngles[g_randomSeed & 7] + 0x800 >> 5);
            data->timer = 32;
            data->turnsToDirection = 0;
            data->hitInterrupts = 1;
            data->dropsOffLedges = 1;
            if ((uint16_t)data->hasChildUnits != 0) {
                Juraid_RemoveChildUnits(self);
            }
        case 1:
            heading = self->rotation.heading + self->turnSpeed;
            self->rotation.heading = heading;
            velocity = self->velocity.z + 32;
            self->velocity.z = velocity;
            if (0 < (int16_t)velocity) {
                self->velocity.z = 0;
            }
            data->timer--;
            if (data->timer == 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
}

/* 0x800E8620 */
void Juraid_SpinAndSkid(Actor *self)
{
    uint8_t nextSoundTimer;
    JuraidData *data = (JuraidData *)&self->data;
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            data->timer = 2048;
            if (self->turnSpeed > 0) {
                self->turnSpeed = 96;
                self->pitchSpeed = 32;
            } else {
                self->turnSpeed = -96;
                self->pitchSpeed = -32;
            }
            data->goalHeading = 1280;
        case 1:
            data->goalHeading -= 96;
            if (data->goalHeading <= 0) {
                self->subPhase = 2;
                if (self->turnSpeed > 0) {
                    self->turnSpeed = 32;
                } else {
                    self->turnSpeed = -32;
                }
            }
            break;
        case 2:
            break;
    }
    self->rotation.heading += self->turnSpeed;
    self->moveHeading += self->pitchSpeed;
    DecelerateToSpeedXZ(self, 768);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->previousAnimation = 0;
    }
    data->timer -= 32;
    if (data->timer <= 0) {
        ENTITY_START_PHASE(self, 3);
    }
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        self->spawn.settings.spawnSetting4--;
        return;
    }
    if (abs(self->velocity.z) > 128) {
        PlaySoundAt(SOUND_JURAID_SKID, &self->position.coordinates);
        self->spawn.settings.spawnSetting4 = 10;
    }
}

/* 0x800E771C */
void Juraid_CircleUntilPlayerNear(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int subPhase;
    int reachedSpeed;
    int distance;
    int heading;
    subPhase = self->subPhase;
    switch (subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 0;
            self->acceleration.z = -8;
            data->turnsToDirection = 0;
            data->hitInterrupts = 1;
            data->dropsOffLedges = 1;
            data->alerted = 1;
        case 1:
            reachedSpeed = AccelerateToSpeedXZ((EntityBody *)self, 512);
            if (reachedSpeed != 0) {
                self->velocity.z = -512;
                self->subPhase = 2;
            }
            break;
        case 2:
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    self->rotation.heading += 32;
    self->moveHeading = self->rotation.heading;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((distance < 4000) || ((data->alerted & 0x80) != 0)) {
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        data->goalHeading = (short)heading;
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800E7C84 */
void Juraid_SteerTowardPlayer(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int angleDelta;
    if (self->subPhase == 0) {
        angleDelta = ShortestAngleDelta12(self->rotation.heading,
                                          GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        if (angleDelta > 0) {
            self->animation = 3;
            if (angleDelta < 24) {
                angleDelta = 24;
            }
        } else {
            self->animation = 5;
            if (angleDelta > -24) {
                angleDelta = -24;
            }
        }
        ((JuraidActorMotion *)self)->motion.accelerationXY = 0;
        /* The second word also clears the head turn. */
        ((JuraidActorMotion *)self)->motion.accelerationZAndHeadTurn = 0;
        self->turnSpeed = angleDelta / 24;
        self->subPhase = 1;
        data->turnsToDirection = 1;
        data->hitInterrupts = 1;
        data->dropsOffLedges = 1;
    }
    self->rotation.heading += self->turnSpeed;
    self->moveHeading = self->rotation.heading;
    AccelerateToSpeedXZ((EntityBody *)self, 1024);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        ENTITY_RESET_PHASE(self);
    }
    self->moveHeading = self->rotation.heading;
}

/* 0x800E7E3C */
void Juraid_StartTurnAround(Actor *self)
{
    int angleDelta;
    JuraidData *data = (JuraidData *)&self->data;
    ENTITY_START_PHASE(self, 1);
    angleDelta = ShortestAngleDelta12(self->rotation.heading,
                                      GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
    if (angleDelta > 0) {
        self->animation = 2;
        self->turnSpeed = 64;
        self->pitchSpeed = 32;
        data->timer = (angleDelta - ANGLE_90) / 32;
    } else {
        self->animation = 4;
        self->turnSpeed = -64;
        self->pitchSpeed = -32;
        data->timer = (-angleDelta - ANGLE_90) / 32;
    }
    self->acceleration.z = -32;
    data->goalHeading = 16;
    self->moveHeading = self->rotation.heading;
    data->turnsToDirection = 1;
    data->hitInterrupts = 1;
    data->dropsOffLedges = 1;
    Juraid_SwingAround(self);
}

/* 0x800E806C */
void Juraid_FinishTurnAndSpeedUp(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int angleDelta;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation++;
        self->acceleration.z = -8;
        angleDelta = ShortestAngleDelta12((int)self->moveHeading, (int)self->rotation.heading);
        self->turnSpeed = angleDelta / 24;
    } else {
        self->moveHeading += self->turnSpeed;
        AccelerateToSpeedXZ((EntityBody *)self, 1024);
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((g_frameCounter & 3) == 0) {
        data->spawnDust = 1;
    }
}

/* 0x800E8144 */
void Juraid_BrakeAndResume(Actor *self)
{
    uint8_t subPhase;
    int reachedSpeed;
    subPhase = self->subPhase;
    switch (subPhase) {
        case 0:
            self->subPhase = 1;
            if (0 < self->turnSpeed) {
                self->animation = 3;
            } else {
                self->animation = 5;
            }
            self->acceleration.z = -128;
            self->moveHeading = self->rotation.heading;
            break;
        case 1:
            reachedSpeed = DecelerateToSpeedXZ(self, 256);
            if (reachedSpeed != 0) {
                self->subPhase = 2;
                self->velocity.z = -256;
            }
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E8280 */
void Juraid_StartTurnToDirection(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int angleDelta;
    int turnSpeed;
    self->moveHeading = self->rotation.heading;
    data->turnsToDirection = 0;
    data->hitInterrupts = 1;
    data->dropsOffLedges = 0;
    self->airborne = 0;
    angleDelta = ShortestAngleDelta12(self->rotation.heading, data->goalHeading);
    if ((uint32_t)(angleDelta + ANGLE_45) > ANGLE_90) {
        ENTITY_START_PHASE(self, 1);
        turnSpeed = angleDelta > 0 ? -32 : 32;
        if (turnSpeed > 0) {
            self->animation = 2;
        } else {
            self->animation = 4;
        }
        self->turnSpeed = (short)turnSpeed;
        data->timer = 32;
        Juraid_PivotToDirection(self);
        return;
    }
    ENTITY_START_PHASE(self, 2);
    turnSpeed = angleDelta > 0 ? -1536 : 1536;
    if (turnSpeed > 0) {
        self->animation = 14;
    } else {
        self->animation = 6;
    }
    self->turnSpeed = (short)turnSpeed / 24;
    PlaySoundAt(SOUND_JURAID_SKID, &self->position.coordinates);
}

/* 0x800E87A4 */
void Juraid_RecoverFromSpin(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int angleDelta;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        if (self->turnSpeed > 0) {
            self->animation = 3;
        } else {
            self->animation = 5;
        }
        self->acceleration.z = -8;
        angleDelta = ShortestAngleDelta12((int)self->moveHeading, (int)self->rotation.heading);
        self->turnSpeed = angleDelta / 24;
    }
    self->moveHeading += self->turnSpeed;
    AccelerateToSpeedXZ((EntityBody *)self, 1024);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        ENTITY_START_PHASE(self, 5);
    }
    if ((g_frameCounter & 3) == 0) {
        data->spawnDust = 1;
    }
}

/* 0x800E887C */
void Juraid_RunOffAfterSpin(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    uint8_t subPhase;
    int reachedSpeed;
    subPhase = self->subPhase;
    switch (subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 1;
            self->acceleration.z = -8;
            self->moveHeading = self->rotation.heading;
            NEXT_RANDOM2();
            data->timer = g_juraidRunDurations[g_randomSeed & 0xf];
            data->turnsToDirection = 1;
        case 1:
            reachedSpeed = AccelerateToSpeedXZ((EntityBody *)self, 1024);
            if (reachedSpeed != 0) {
                self->subPhase = 2;
                self->velocity.z = -1024;
            }
        case 2:
            data->timer--;
            if (data->timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800E8988 */
void Juraid_FallAndBounce(Actor *self)
{
    uint8_t landingAnimation;
    JuraidData *data = (JuraidData *)&self->data;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            landingAnimation = g_juraidLandingAnimations[self->animation];
            self->animation = landingAnimation;
            self->velocity.y = -384;
            data->turnsToDirection = 0;
            data->hitInterrupts = 1;
            data->dropsOffLedges = 0;
            self->rotation.pitch = 0;
            PlaySoundAt(SOUND_JURAID_HOP, &self->position.coordinates);
        case 1:
            self->velocity.y += 64;
            if (512 < self->velocity.y) {
                ENTITY_START_PHASE(self, 2);
            }
        case 2:
            if ((signed char)self->airborne == 0) {
                ENTITY_START_PHASE(self, 3);
                self->velocity.y = -(self->velocity.y >> 1);
                self->airborne = 1;
                PlaySoundAt(SOUND_JURAID_LAND, &self->position.coordinates);
            }
            break;
        case 3:
            self->velocity.y += 64;
            if (512 < self->velocity.y) {
                ENTITY_START_PHASE(self, 4);
            }
        case 4:
            if ((signed char)self->airborne == 0) {
                ENTITY_START_PHASE(self, 5);
                if (self->animation == 2) {
                    self->animation = 3;
                }
                if (self->animation == 4) {
                    self->animation = 5;
                }
                data->turnsToDirection = 1;
                data->dropsOffLedges = 1;
                PlaySoundAt(SOUND_JURAID_LAND, &self->position.coordinates);
            }
            break;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (data->alerted == 0) {
                    self->step = 1;
                } else {
                    self->step = 0;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
}

/* 0x800E922C */
void Juraid_DropPickupsAndRemove(Actor *self)
{
    Model *deathEffect;
    EntityStats *stats;
    deathEffect = CreateCommonModel();
    if (deathEffect != 0) {
        deathEffect->flags = 1;
        deathEffect->spawnFlags |= 2;
        deathEffect->type = 7;
        deathEffect->variant = 1;
        deathEffect->position = self->position;
        deathEffect->spawn.values.spawnValue = 0x100;
        deathEffect->spawn.values.spawnValue2 = 4;
    }
    stats = g_entityStats[self->type] + self->statsRow;
    DropPickups(&self->position.coordinates, stats->dropTable);
    RemoveActor(self);
}

/* 0x800E98FC */
void Juraid_SpawnChildUnits(Actor *self)
{
    Unit *unit;
    uint16_t *positions;
    uint8_t *unitIds;
    uint32_t count;
    JuraidData *data = JURAID_DATA(self);
    positions = (uint16_t *)g_juraidUnitPositions;
    unitIds = (uint8_t *)&data->hasChildUnits;
    count = 1;
    do {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 6;
            unit->variant = 1;
            unit->spawnFlags |= 6;
            unit->phase = 4;
            unit->subPhase = 0;
            unit->spawn.owner = (EntityBody *)self;
            unit->position.x = positions[0];
            unit->position.y = positions[1];
            unit->position.z = positions[2];
            unit->extra.part = 0;
            *unitIds = unit->index;
            unitIds++;
            positions += 4;
        } else {
            uint8_t *childUnitIds = (uint8_t *)&data->hasChildUnits;
            childUnitIds[count] = 0;
        }
    } while (count-- > 0);
}

/* 0x800E9524 */
uint32_t Juraid_MoveWithCollision(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int floorHeight;
    uint32_t collision = 0;
    if ((self->flags & ENTITY_ACTIVE) == 0)
        return 0;
    if (TestEntityMapCollision((EntityBody *)self) != 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int32_t)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
    }
    data->direction = collision & COLLISION_WALL;
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne == 0) {
        if ((floorHeight - self->position.components.y.parts.units > 16) && data->dropsOffLedges != 0) {
            return 1;
        }
    } else {
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) == 0)
            return 0;
        self->airborne = 0;
    }
    self->position.components.y.parts.units = (short)floorHeight;
    return 0;
}

/* 0x800E7AFC */
void Juraid_RunStraight(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    int distance;
    int angleDelta;
    int turnWindow;
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 1;
            self->acceleration.x = 0;
            self->acceleration.z = -8;
            data->timer = g_juraidTurnDelays[NEXT_RANDOM2() & 7];
            data->turnsToDirection = 1;
            data->hitInterrupts = 1;
            data->dropsOffLedges = 1;
            data->alerted = 0;
        case 1:
            if (AccelerateToSpeedXZ((EntityBody *)self, 1024) != 0) {
                self->subPhase = 2;
                self->velocity.z = -1024;
            }
            break;
        case 2:
            break;
    }
    self->moveHeading = self->rotation.heading;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    data->timer--;
    if (data->timer == 0) {
        angleDelta = ShortestAngleDelta12(self->rotation.heading,
                                          GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        turnWindow = distance > 1000 ? 128 : 512;
        if ((uint32_t)(angleDelta + turnWindow) > (uint32_t)(turnWindow * 2)) {
            if ((uint32_t)(angleDelta + ANGLE_90) > ANGLE_180) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                ENTITY_START_PHASE(self, 1);
            }
            return;
        }
        self->subPhase = 0;
    }
}

/* 0x800E76E0 */
void Juraid_PatrolUntilPlayerNear(Actor *self)
{
    g_juraidPatrolPhases[(uint32_t)self->phase](self);
}

/* 0x800E90A8 */
void Juraid_SpawnModelAtRandomPart(Actor *self)
{
    JuraidData *data = (JuraidData *)&self->data;
    PartPosition *partPosition;
    Model *model;
    if (self->phase == 0) {
        self->phase = 1;
        NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, g_randomSeed & 7);
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = partPosition->x;
            model->position.components.y.parts.units = partPosition->y;
            model->position.components.z.parts.units = partPosition->z;
            NEXT_RANDOM2();
            model->spawn.values.spawnValue = (g_randomSeed & 3) * 0x10 + 0x40;
            model->spawn.values.spawnValue2 = 1;
            self->tint = 0x421f;
        }
        data->timer = 4;
    }
    if (data->goalHeading * 4 + (int)data->timer < 25) {
        self->spawn.settings.spawnSetting3 = 1;
    }
    data->timer--;
    if (data->timer == 0) {
        data->goalHeading--;
        if (data->goalHeading != 0) {
            self->phase = 0;
            return;
        }
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E99EC */
void Juraid_RemoveChildUnits(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    uint8_t *unitId;
    uint32_t count;
    uint32_t previousIndex;
    Unit *unit;
    unitId = (uint8_t *)&data->hasChildUnits;
    count = 1;
    do {
        if (*unitId != 0) {
            unit = &UNIT_POOL_ENTRIES[*unitId - UNIT_FIRST_INDEX];
            if ((unit->flags & ENTITY_ACTIVE) != 0) {
                RemoveUnit(unit);
            }
        }
        unitId++;
        previousIndex = count;
        count--;
    } while (previousIndex != 0);
    data->hasChildUnits = 0;
}

/* 0x800E92E0 */
void Juraid_SetHitSpheres(Actor *self)
{
    EntityStats *stats;
    JuraidData *data;
    PartPosition *partPosition;
    uint32_t mode;
    uint32_t attack;
    uint32_t noLockOn;
    ShortVector sphereCenter;
    stats = g_entityStats[self->type] + self->statsRow;
    data = (JuraidData *)&self->data;
    data->hit.flags = 0;
    data->secondHit.flags = 0;
    if (self->life >= 0) {
        mode = HIT_BODY;
        attack = stats->contactDamage;
    } else {
        mode = HIT_TOUCH;
        attack = 0;
    }
    noLockOn = (signed char)self->spawn.settings.spawnSetting3 != 0 ? HIT_NO_LOCK_ON : 0;
    partPosition = GetModelPartPosition(self, 0);
    sphereCenter.x = partPosition->x;
    sphereCenter.y = partPosition->y - 48;
    sphereCenter.z = partPosition->z;
    AddHitSphere(&sphereCenter.x, &data->hit,
                 (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x14, mode | attack);
    partPosition = GetModelPartPosition(self, 7);
    sphereCenter.x = partPosition->x;
    sphereCenter.y = partPosition->y + 64;
    sphereCenter.z = partPosition->z;
    AddHitSphere(&sphereCenter.x, &data->secondHit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400018),
                 mode | attack);
    data->secondHit.x = sphereCenter.x;
    data->secondHit.z = sphereCenter.z;
    if (data->attackSphere != 0) {
        partPosition = GetModelPartPosition(self, 2);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 3);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 5);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 6);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        data->attackSphere = 0;
    }
    partPosition = GetModelPartPosition(self, 0);
    data->hit.x = partPosition->x;
    data->hit.z = partPosition->z;
}

/* 0x800E85A4 */
void Juraid_BrakeBeforeSpin(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    DecelerateToSpeedXZ(self, 768);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->previousAnimation = 0;
    }
    data->timer--;
    if (data->timer == 0) {
        ENTITY_START_PHASE(self, 2);
        self->spawn.settings.spawnSetting4 = 0;
    }
    data->spawnDust = 1;
}

/* 0x800E978C */
void Juraid_SpawnDustAlongPart(Actor *self)
{
    PartPosition *partPosition;
    Unit *unit;
    int selfX;
    int selfZ;
    int randomStep;
    int alongX;
    int alongZ;
    uint32_t seed;
    partPosition = GetModelPartPosition(self, 8);
    seed = (((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    g_randomSeed = seed;
    randomStep = (uint16_t)seed % 5 - 3;
    selfX = self->position.components.x.parts.units;
    selfZ = self->position.components.z.parts.units;
    alongX = (partPosition->x - selfX >> 4) * randomStep;
    alongZ = (partPosition->z - selfZ >> 4) * randomStep;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0;
        unit->spawnFlags |= 2;
        unit->variant = 3;
        unit->position.x = (short)(selfX + alongX);
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = (short)(selfZ + alongZ);
        unit->spawn.values.spawnValue = 0x80;
    }
    g_randomSeed = (((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    if ((g_randomSeed & 3) == 0) {
        SpawnEffectUnitByKind(selfX + alongX, self->position.components.y.parts.units, selfZ + alongZ,
                              GetMapCellZone(&self->position.coordinates));
    }
}

/* 0x800E7F6C */
void Juraid_SkidWhileTurning(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    if (self->subPhase == 0) {
        self->subPhase = 1;
        if (self->turnSpeed > 0) {
            self->turnSpeed = 48;
        } else {
            self->turnSpeed = -48;
        }
    }
    self->rotation.heading += self->turnSpeed;
    self->moveHeading += self->pitchSpeed;
    DecelerateToSpeedXZ(self, 384);
    data->timer--;
    if (data->timer <= 0) {
        ENTITY_START_PHASE(self, 3);
    }
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        if (abs(self->velocity.z) > 128) {
            PlaySoundAt(SOUND_JURAID_SKID, &self->position.coordinates);
            self->spawn.settings.spawnSetting4 = 10;
            return;
        }
    } else {
        --self->spawn.settings.spawnSetting4;
    }
}
