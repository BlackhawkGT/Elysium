#include "ps1_libc.h"
#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "fingerii.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "fingerii_abandoned_mine.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "event_scene.h"
#include "fingerii_calbania_controller.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_records.h"
#include "hit_record.h"
#include "player_position_words.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "servbot_mole.h"
#include "sound_names.h"
#include "entity_model_parts.h"

/* 0x800ED998 */
void Fingerii_RunVariantState_FacePlayerInPlace(Actor *self, FingeriiRisingData *data)
{
    short playerHeading;
    int angleDiff;
    int absoluteAngle;
    switch (self->step) {
        case 0:
            if (self->phase == 0) {
                *(short *)&self->phase = 1;
                self->animation = 1;
                data->extra.timer = NEXT_RANDOM2() & 0xff;
            }
            playerHeading = (short)GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = playerHeading;
            angleDiff = (self->rotation.heading - playerHeading) & ANGLE_MASK;
            if (angleDiff > ANGLE_180) {
                angleDiff -= ANGLE_360;
            }
            absoluteAngle = abs(angleDiff);
            if (absoluteAngle > 32) {
                TurnEntityTowardNoSnap((struct EntityBody *)self, playerHeading, 32);
                self->animation = 4;
            } else {
                self->rotation.heading = playerHeading;
                self->animation = 1;
            }
            data->extra.timer++;
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
                return;
            }
            if (Fingerii_GetDistanceToPlayer(self) < 1536 && (data->extra.timer & 0x1f) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 1:
            if (Fingerii_CheckPlayerLeftZone(self, data) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            if (Fingerii_CountDownWatchTimer(self, data) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
        default:
            if (Fingerii_PlayAnimation7(self, data) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800ECA2C */
void Fingerii_CalbaniaPlains_TurnAwayFromWalls(Actor *self)
{
    int wallHit;
    int angleDiff;
    int absoluteAngle;
    short targetHeading;
    FingeriiData *data = FINGERII_DATA(self);
    wallHit = data->mapCollision;
    if (wallHit < 0) {
        self->position.coordinates = self->previousPosition;
        return;
    }
    if (wallHit != 0 && data->turnTime == 0) {
        switch (wallHit & 0xf00) {
            case 0x200:
                data->targetHeading = ANGLE_270;
                break;
            case 0x400:
                data->targetHeading = 0;
                break;
            case 0x500:
                data->targetHeading = ANGLE_45;
                break;
            case 0x900:
                data->targetHeading = ANGLE_135;
                break;
            case 0x800:
                data->targetHeading = ANGLE_180;
                break;
            case 0xa00:
                data->targetHeading = ANGLE_225;
                break;
            case 0x100:
                data->targetHeading = ANGLE_90;
                break;
            case 0x600:
                data->targetHeading = ANGLE_315;
                break;
        }
        angleDiff = (self->rotation.heading - data->targetHeading) & ANGLE_MASK;
        if (angleDiff > ANGLE_180) {
            angleDiff -= ANGLE_360;
        }
        data->turnTime = (abs(angleDiff) / 32) >> 2;
    }
    targetHeading = data->targetHeading;
    angleDiff = (self->rotation.heading - targetHeading) & ANGLE_MASK;
    if (angleDiff > ANGLE_180) {
        angleDiff -= ANGLE_360;
    }
    absoluteAngle = abs(angleDiff);
    if (absoluteAngle > 32) {
        TurnEntityTowardNoSnap((struct EntityBody *)self, targetHeading, 32);
    } else {
        self->rotation.heading = targetHeading;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
    if (data->turnTime > 0) {
        data->turnTime--;
    }
}

/* 0x800EEB04 */
void Fingerii_TurnToDirectionAndMove(Actor *self, FingeriiRisingData *data)
{
    int wallHit;
    int angleDiff;
    int absoluteAngle;
    short targetHeading;
    wallHit = data->mapCollision;
    if (wallHit < 0) {
        self->position.coordinates = self->previousPosition;
        return;
    }
    if (wallHit != 0 && data->turnTime == 0) {
        switch (wallHit & 0xf00) {
            case 0x200:
                data->targetHeading = ANGLE_270;
                break;
            case 0x400:
                data->targetHeading = 0;
                break;
            case 0x500:
                data->targetHeading = ANGLE_45;
                break;
            case 0x900:
                data->targetHeading = ANGLE_135;
                break;
            case 0x800:
                data->targetHeading = ANGLE_180;
                break;
            case 0xa00:
                data->targetHeading = ANGLE_225;
                break;
            case 0x100:
                data->targetHeading = ANGLE_90;
                break;
            case 0x600:
                data->targetHeading = ANGLE_315;
                break;
        }
        angleDiff = (self->rotation.heading - data->targetHeading) & ANGLE_MASK;
        if (angleDiff > ANGLE_180) {
            angleDiff -= ANGLE_360;
        }
        data->turnTime = (abs(angleDiff) / 32) >> 2;
    }
    targetHeading = data->targetHeading;
    angleDiff = (self->rotation.heading - targetHeading) & ANGLE_MASK;
    if (angleDiff > ANGLE_180) {
        angleDiff -= ANGLE_360;
    }
    absoluteAngle = abs(angleDiff);
    if (absoluteAngle > 32) {
        TurnEntityTowardNoSnap((struct EntityBody *)self, targetHeading, 32);
    } else {
        self->rotation.heading = targetHeading;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
    if (data->turnTime > 0) {
        data->turnTime--;
    }
}

/* 0x800ECC14 */
uint32_t Fingerii_RollRandomAction(Actor *self)
{
    FingeriiData *data = FINGERII_DATA(self);
    uint32_t seed;
    if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
        return 0;
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        return 0;
    }
    seed = g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    if ((seed & 3) != 0) {
        return 0;
    }
    seed = g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    data->action = ((uint8_t)seed & 1) + 1;
    return 1;
}

/* 0x800EC86C */
void Fingerii_CalbaniaPlains_TakeDamage(Actor *self)
{
    FingeriiData *data = FINGERII_DATA(self);
    int damage;
    int noLockOn;
    int16_t fingerBase[3];
    void *fingerTip;
    if ((data->statusData.status & FINGERII_INVULNERABLE) == 0) {
        damage = data->hit.flags & HIT_DAMAGE;
        if (damage != 0 && (data->hit.flags & HIT_FROM_PLAYER) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (AddEntityLife(self, -damage) != 0) {
                ENTITY_START_STATE(self, 2);
                self->step = 1;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else if ((data->statusData.status & 8) == 0 && self->life < (short)((short)self->maxLife >> 1) &&
                       self->state == 1) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~(FINGERII_GLOW | FINGERII_THROW) | 0xa8;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            }
        }
    }
    fingerBase[0] = self->position.components.x.parts.units;
    fingerBase[1] = self->position.components.y.parts.units;
    fingerBase[2] = self->position.components.z.parts.units;
    fingerTip = GetModelPartPosition(self, 1);
    noLockOn = ((data->statusData.status & FINGERII_INVULNERABLE) != 0) << 19;
    AddHitCapsule(fingerTip, 16, fingerBase, 16, &data->hit,
                  (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x2000,
                  g_entityStats[self->type][self->statsRow].contactDamage << 2 | HIT_BODY);
    data->hit.flags = 0;
    data->hit.x = fingerBase[0];
    data->hit.z = fingerBase[2];
}

/* 0x800ED7E8 */
void Fingerii_TakeDamage(Actor *self, FingeriiRisingData *data)
{
    int damage;
    int noLockOn;
    int16_t fingerBase[3];
    void *fingerTip;
    if ((data->statusData.status & FINGERII_INVULNERABLE) == 0) {
        damage = data->hit.flags & HIT_DAMAGE;
        if (damage != 0 && (data->hit.flags & HIT_FROM_PLAYER) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (AddEntityLife(self, -damage) != 0) {
                ENTITY_START_STATE(self, 2);
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else if ((data->statusData.status & 8) == 0 && self->life < ((short)self->maxLife >> 1) &&
                       self->state == 1) {
                self->step = 255;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~(FINGERII_GLOW | FINGERII_THROW) | 0xa8;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            }
        }
    }
    fingerBase[0] = self->position.components.x.parts.units;
    fingerBase[1] = self->position.components.y.parts.units;
    fingerBase[2] = self->position.components.z.parts.units;
    fingerTip = GetModelPartPosition(self, 1);
    noLockOn = ((data->statusData.status & FINGERII_INVULNERABLE) != 0) << 19;
    AddHitCapsule(fingerTip, 16, fingerBase, 16, &data->hit,
                  (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x2000,
                  g_entityStats[self->type][self->statsRow].contactDamage << 2 | HIT_BODY);
    data->hit.flags = 0;
    data->hit.x = fingerBase[0];
    data->hit.z = fingerBase[2];
}
