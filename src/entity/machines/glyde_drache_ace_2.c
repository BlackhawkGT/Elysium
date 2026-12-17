#include "glyde_drache_variant3.h"
#include "glyde_drache_nino_states.h"
#include "glyde_drache_wandering.h"
#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "player_position_words.h"
#include "random.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "hit_record.h"
#include "player.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "glyde_drache_attack_timer.h"

/* 0x800F6BFC */
void GlydeDrache_WanderAndWatchPlayer(Model *self)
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

/* 0x800EF5A8 */
void GlydeDrache_NinoRoof_Fight(Model *self)
{
    GlydeDracheWork *work = (GlydeDracheWork *)&self->data;
    GlydeDracheData *data = &work->fields;
    switch (GlydeDrache_ApplyDamage(self)) {
        case 1:
            if ((work->words.motionFlags & 0x1004) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            GlydeDrache_NinoRoof_SpinAndCrash(self);
            return;
    }
    g_glydeDracheNinoRoofSteps[self->step](self);
    if (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self)) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if (data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_NinoRoof_TestMapCollision(self);
    if (data->waitTimerData.turning.countdown) {
        data->waitTimerData.turning.countdown--;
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

uint8_t g_wanderingDracheCruiseTimes[16] = { 40, 50, 40, 30, 40, 30, 40, 50, 40, 30, 40, 50, 40, 30, 40, 50 };

uint8_t g_wanderingDracheStraightTimes[16] = { 30, 60, 30, 40, 50, 70, 40, 40, 40, 30, 50, 70, 50, 60, 40, 60 };

/* 0x801027F8 */
CollisionShape g_glydeDracheAceVariant3CollisionShape = { -104, 104, -184, 224, -250, 250 };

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
