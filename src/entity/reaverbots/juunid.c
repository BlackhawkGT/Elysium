#include "angles.h"
#include "audio_listener.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "juunid_dispatch.h"
#include "juunid_model_collision.h"
#include "juunid_work.h"
#include "life_and_energy.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

void Juunid_ResetMotion(Model *self);

typedef struct JuunidScaleWork {
    ShortVector acceleration;
    int16_t scaleOffset;
} JuunidScaleWork;

typedef union JuunidModelScale {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, acceleration.x)];
        JuunidScaleWork scaleWork;
    } motion;
} JuunidModelScale;

/* 0x800F2358 */
void Juunid_RunMoveSteps(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    if ((JUUNID_MOTION(self)->behaviorFlags & JUUNID_IGNORES_HITS) == 0 && Juunid_TakeDamage(self) < 0)
        return;
    g_juunidMoveSteps[self->step](self);
    Juunid_MoveWithCollision(self);
}

/* 0x800F305C */
void Juunid_UpdateScale(Model *self)
{
    JuunidScaleWork *data = &((JuunidModelScale *)self)->motion.scaleWork;
    self->scale.x = data->scaleOffset + 640;
    self->scale.y = data->scaleOffset + 640;
    self->scale.z = data->scaleOffset + 640;
}

/* 0x800F2444 */
void Juunid_Patrol(Model *self)
{
    uint16_t value;
    short x0, z0, z1, x1;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    switch (self->phase) {
        case 0:
            motion->behaviorFlags = 0;
            if (self->moveHeading != self->rotation.heading) {
                self->phase = 2;
            } else {
                self->phase = 1;
            }
            self->travelHeadingData.bobStep = 1;
            self->velocity.y = 0;
            self->velocity.z = -64;
            break;
        case 1:
            if (motion->pitchSpeed <= 512) {
                self->phase = 2;
                motion->acceleration.x = 128;
            }
            break;
        case 2:
            self->rotation.heading += 8;
            motion->acceleration.x--;
            if (motion->acceleration.x == 0) {
                self->phase = 1;
                value = (self->moveHeading + ANGLE_90) & ANGLE_MASK;
                self->rotation.heading = self->moveHeading = value;
                motion->pitchSpeed = 2048;
            }
            break;
    }
    if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) > 8) {
        self->travelHeadingData.bobStep = -self->travelHeadingData.bobStep;
    }
    self->velocity.y += self->travelHeadingData.bobStep;
    self->position.components.y.parts.units -= self->velocity.y;
    value = motion->pitchSpeed;
    if (value < 4) {
        self->velocity.z = -(value << 4);
        motion->pitchSpeed = 0;
    } else {
        motion->pitchSpeed = value - 4;
        self->velocity.z = -64;
    }
    MovePositionAtHeading(&self->position.coordinates, self->moveHeading, 0, 0, self->velocity.z);
    z1 = 0;
    x1 = z1;
    z0 = z1;
    x0 = z1;
    switch ((self->moveHeading & ANGLE_MASK) >> 10) {
        case 0:
            x0 = self->position.components.x.parts.units - 384;
            x1 = self->position.components.x.parts.units + 384;
            z0 = self->position.components.z.parts.units - (motion->pitchSpeed + 384);
            z1 = self->position.components.z.parts.units;
            break;
        case 1:
            x0 = self->position.components.x.parts.units - (motion->pitchSpeed + 384);
            x1 = self->position.components.x.parts.units;
            z0 = self->position.components.z.parts.units - 384;
            z1 = self->position.components.z.parts.units + 384;
            break;
        case 2:
            x0 = self->position.components.x.parts.units - 384;
            x1 = self->position.components.x.parts.units + 384;
            z0 = self->position.components.z.parts.units;
            z1 = self->position.components.z.parts.units + (motion->pitchSpeed + 384);
            break;
        case 3:
            x0 = self->position.components.x.parts.units;
            x1 = self->position.components.x.parts.units + (motion->pitchSpeed + 384);
            z0 = self->position.components.z.parts.units - 384;
            z1 = self->position.components.z.parts.units + 384;
            break;
    }
    if ((uint32_t)(g_player.position.components.x.parts.units - x0) < (uint32_t)(x1 - x0) &&
        (uint32_t)(g_player.position.components.z.parts.units - z0) < (uint32_t)(z1 - z0)) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F326C */
int Juunid_MoveWithCollision(Model *self)
{
    int zone;
    uint32_t flags;
    JUUNID_MOTION(self)->contactFlags = 0;
    if (TestEntityMapCollision(self) < 0) {
        flags = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int32_t)flags < 0)
            self->position.coordinates = self->previousPosition;
        if (flags & (COLLISION_FLOOR | COLLISION_CEILING)) {
            self->position.coordinates = self->previousPosition;
            return 1;
        }
    } else {
        zone = FindAreaZone(&self->position.coordinates);
        if (zone != 0)
            CollideEntityWithAreaZone((struct EntityBody *)self, zone);
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800F23C8 */
void Juunid_StartPatrol(Model *self)
{
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    Juunid_ResetMotion(self);
    motion->behaviorFlags = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F2408 */
void Juunid_ResetMotion(Model *self)
{
    JuunidScaleWork *data = &((JuunidModelScale *)self)->motion.scaleWork;
    *(uint32_t *)&self->velocity = 0;
    self->moveHeading = self->rotation.heading;
    data->acceleration.z = 64;
    data->scaleOffset = -474;
    Juunid_UpdateScale(self);
}

/* 0x800F3314 */
int Juunid_SetContactFlags(Model *self)
{
    uint32_t flags = self->entityCollision;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    if (flags != 0) {
        if (flags & ENTITY_CONTACT_Z)
            motion->contactFlags |= 1;
        if (flags & ENTITY_CONTACT_X)
            motion->contactFlags |= 2;
        if (flags & (COLLISION_FLOOR | COLLISION_CEILING)) {
            *(volatile uint8_t *)&self->airborne = 0;
            motion->contactFlags |= 4;
        }
    }
    return 0;
}

/* 0x800F22F4 */
void Juunid_SwapToModelVariant0(Model *self)
{
    uint8_t variant = 0;
    FreeModelPartGroups(self);
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->collisionShape = &g_juunidVariant0CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    Juunid_UpdateScale(self);
}

/* 0x800F228C */
void Juunid_SwapToModelVariant1(Model *self)
{
    uint8_t variant = 1;
    FreeModelPartGroups(self);
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->collisionShape = &g_juunidCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    Juunid_UpdateScale(self);
}

/* 0x800FB858 */
CollisionShape g_juunidVariant0CollisionShape = { -192, 192, -192, 192, -192, 192 };

extern ModelFunc g_juunidStates[];

/* 0x800F1EF8 */
void UpdateJuunid(Model *self)
{
    TwoHitData *hits;
    EntityStats *stats;
    int hitState;
    int noLockOn;
    int shiftZ;
    ShortVector pos;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    hits = (TwoHitData *)&self->data;
    Juunid_SetContactFlags(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_juunidStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        stats = g_entityVariantStats[self->type];
        hitState = (signed char)motion->behaviorFlags;
        pos.x = self->position.components.x.parts.units;
        pos.y = self->position.components.y.parts.units;
        pos.z = self->position.components.z.parts.units;
        hits->hit.flags = 0;
        hits->hit.x = self->previousPosition.x.parts.units;
        hits->hit.z = self->previousPosition.z.parts.units;
        hits->secondHit.flags = 0;
        hits->secondHit.x = self->previousPosition.x.parts.units;
        hits->secondHit.z = self->previousPosition.z.parts.units;
        if ((hitState & JUUNID_NO_HIT_SPHERE) == 0) {
            noLockOn = ((hitState & JUUNID_NO_LOCK_ON) != 0) << 19;
            if ((hitState & JUUNID_ROLLING) == 0) {
                AddHitSphere(&pos.x, &hits->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 ((uint16_t)motion->acceleration.z >> 2),
                             stats->contactDamage | HIT_BODY);
            } else {
                AddHitSphere(&pos.x, &hits->secondHit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 ((uint16_t)motion->acceleration.z >> 2),
                             stats->attackDamage | (HIT_KNOCKDOWN | HIT_ARMOR));
                pos.x -=
                    (uint16_t)motion->acceleration.z * rcossin_tbl[(self->rotation.heading & ANGLE_MASK) * 2] >> 12;
                shiftZ =
                    (uint16_t)motion->acceleration.z * *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                    12;
                pos.z -= shiftZ + (shiftZ >> 1);
                AddHitSphere(&pos.x, &hits->hit,
                             (uint32_t)self->index << 24 |
                                 (((uint16_t)motion->acceleration.z >> 3 | 0x480000) & 0x00ffffffu),
                             stats->shotDamage | (HIT_BODY | HIT_KNOCKDOWN));
            }
        }
        AddShadow((struct EntityBody *)self, (uint16_t)motion->acceleration.z, 512, 0);
    }
}

/* 0x800F216C */
void Juunid_Init(Model *self)
{
    EntityStats *stats;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    ShortVector *acceleration = &motion->acceleration;
    TwoHitData *hits = (TwoHitData *)&self->data;
    int attached;
    int life;
    self->variant = 1;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_juunidCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.values.spawnValue = (uint16_t)self->spawn.settings.spawnSetting * 0x200 - 0x85;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(hits, &self->data.words[3]);
    ZeroWordRange(motion, &motion->pitchAcceleration);
    hits->hit.x = self->position.components.x.parts.units;
    hits->hit.z = self->position.components.z.parts.units;
    hits->hit.flags = 0;
    hits->secondHit.x = self->position.components.x.parts.units;
    hits->secondHit.z = self->position.components.z.parts.units;
    hits->secondHit.flags = 0;
    motion->pitchSpeed = 2048;
    self->spawn.values.spawnValue = self->position.components.y.parts.units;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2E78 */
void Juunid_ExplodeAndDropPickups(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    unsigned int phase;
    short value;
    Model *deathEffect;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    phase = self->phase;
    self->tint = ENTITY_TINT_FLASH;
    if (phase == 0) {
        self->phase = 1;
        self->velocity.y = 0;
        self->velocity.z = 0;
        motion->acceleration.x = 40;
        CountEnemyDefeat();
        deathEffect = CreateCommonModel();
        if (deathEffect != 0) {
            deathEffect->flags = 1;
            deathEffect->type = 8;
            deathEffect->variant = 0;
            deathEffect->spawnFlags |= 2;
            deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
            deathEffect->position.components.y.parts.units = self->position.components.y.parts.units;
            deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
            deathEffect->spawn.values.spawnValue = motion->acceleration.z;
            deathEffect->spawn.values.spawnValue2 = (uint16_t)motion->acceleration.x;
        }
        self->travelHeadingData.rollStep = self->travelHeadingData.rollStep >> 1;
    }
    if ((motion->behaviorFlags & JUUNID_ROLLING) != 0) {
        if (self->velocity.x > 0) {
            value = self->velocity.x - self->travelHeadingData.rollStep;
            self->velocity.x = value;
            self->rotation.roll += value;
        } else {
            self->rotation.roll += self->travelHeadingData.rollStep;
        }
    }
    if (((uint16_t)motion->acceleration.x & 1) != 0) {
        self->tint = 0x4214;
    }
    if (motion->acceleration.x < 25) {
        motion->behaviorFlags |= JUUNID_NO_LOCK_ON;
    }
    value = motion->acceleration.x - 1;
    motion->acceleration.x = value;
    if (value == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityVariantStats[self->type]->dropTable);
        RemoveModel(self);
        return;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    Juunid_MoveWithCollision(self);
}

/* 0x800F3094 */
/* Coordinate offsets wrap to 16 bits before the player-distance test. */
int Juunid_TakeDamage(Model *self)
{
    TwoHitData *data = (TwoHitData *)&self->data;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    uint32_t damage;
    int damageTaken;
    short x;
    short z;
    damage = data->secondHit.flags & HIT_DAMAGE;
    if (damage != 0 && (data->secondHit.flags & HIT_HEAVY) != 0 && AddEntityLife(self, -damage) != 0) {
        ENTITY_START_STATE(self, 2);
        return -1;
    }
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (self->step != 2) {
                z = 0;
                x = 0;
                switch ((self->moveHeading & ANGLE_MASK) >> 10) {
                    case 0:
                        x = self->position.components.x.parts.units - 2432;
                        z = self->position.components.z.parts.units - (motion->pitchSpeed + 384);
                        break;
                    case 1:
                        x = self->position.components.x.parts.units - (motion->pitchSpeed + 384);
                        z = self->position.components.z.parts.units - 384;
                        break;
                    case 2:
                        x = self->position.components.x.parts.units - 384;
                        z = self->position.components.z.parts.units + (short)(motion->pitchSpeed - 2432);
                        break;
                    case 3:
                        x = self->position.components.x.parts.units + (short)(motion->pitchSpeed - 2432);
                        z = self->position.components.z.parts.units - 2432;
                        break;
                }
                if ((uint32_t)(g_player.position.components.x.parts.units - x) < 2816 &&
                    (uint32_t)(g_player.position.components.z.parts.units - z) < 2816) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            damageTaken = damage;
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            ENTITY_START_STATE(self, 2);
            return -1;
        }
        return 1;
    }
    return 0;
}

/* 0x800F2C04 */
void Juunid_StopRolling(Model *self)
{
    uint8_t flags;
    JuunidMotionWork *data = JUUNID_MOTION(self);
    short speed;
    short targetHeading;
    switch (self->phase) {
        case 0:
            self->velocity.z = 0;
            flags = data->behaviorFlags;
            if ((flags & JUUNID_PLAYER_AHEAD) != 0) {
                data->acceleration.x = (uint16_t)(data->pitchSpeed >> 2) * 8;
                if (data->acceleration.x > 1024) {
                    data->acceleration.x = 1024;
                }
                targetHeading = self->moveHeading + ANGLE_90;
                data->acceleration.x = targetHeading - data->acceleration.x;
                data->behaviorFlags &= ~JUUNID_PLAYER_AHEAD;
            } else {
                data->pitchSpeed = 2048 - data->pitchSpeed;
                self->moveHeading = (self->moveHeading - ANGLE_180) & ANGLE_MASK;
                data->acceleration.x = (uint16_t)(data->pitchSpeed >> 2) * 8;
                if (data->acceleration.x > 1024) {
                    data->acceleration.x = 1024;
                }
                targetHeading = self->moveHeading + ANGLE_90;
                data->acceleration.x = targetHeading - data->acceleration.x;
            }
            self->phase = 1;
        case 1:
            break;
        default:
            return;
    }
    data->acceleration.y = 4;
    if (TurnEntityToward((struct EntityBody *)self, data->acceleration.x, 64) == 0) {
        data->acceleration.y--;
    }
    if (self->velocity.x > 0) {
        speed = self->velocity.x - self->travelHeadingData.rollStep;
        self->velocity.x = speed;
        self->rotation.roll += speed;
    } else {
        self->rotation.roll += self->travelHeadingData.rollStep;
        if ((int)(self->rotation.roll & ANGLE_MASK) - self->travelHeadingData.rollStep < 0) {
            self->rotation.roll = 0;
            data->acceleration.y--;
        }
    }
    if ((uint16_t)data->acceleration.z > 64) {
        data->acceleration.z -= 8;
    } else {
        data->acceleration.y--;
        data->acceleration.z = 64;
    }
    if (data->scaleOffset > -474) {
        data->scaleOffset -= 8;
    } else {
        data->acceleration.y--;
        data->scaleOffset = -474;
    }
    Juunid_UpdateScale(self);
    if (data->acceleration.y == 0) {
        if ((self->rotation.heading & ANGLE_MASK) != (self->moveHeading & ANGLE_MASK)) {
            data->acceleration.x = (data->pitchSpeed >> 2) + 1;
        }
        Juunid_SwapToModelVariant1(self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F2734 */
void Juunid_RollAtPlayer(Model *self)
{
    uint16_t distanceLeft;
    int turnLeft;
    int headingDelta;
    short turnAmount;
    uint32_t heading;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    switch (self->phase) {
        case 0:
            motion->behaviorFlags = 32;
            Juunid_SwapToModelVariant0(self);
            self->velocity.z = 0;
            PlaySoundAt(SOUND_JUUNID_TRANSFORM, &self->position.coordinates);
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            headingDelta = (self->moveHeading & ANGLE_MASK) - (heading & ANGLE_MASK);
            if (ANGLE_360 < headingDelta + 2048U) {
                headingDelta = (-headingDelta ^ 0xfffU) + 1;
            }
            if (headingDelta + 1024U < ANGLE_180) {
                turnAmount = (motion->pitchSpeed / 48) * 64;
                motion->acceleration.x = turnAmount;
                if (1024 < turnAmount) {
                    motion->acceleration.x = 1024;
                }
                motion->acceleration.x = (uint16_t)self->moveHeading + ANGLE_90 - (uint16_t)motion->acceleration.x;
                motion->behaviorFlags |= JUUNID_PLAYER_AHEAD;
            } else {
                motion->pitchSpeed = 2048 - motion->pitchSpeed;
                self->moveHeading = (self->moveHeading - ANGLE_180) & ANGLE_MASK;
                turnAmount = (motion->pitchSpeed / 48) * 64;
                motion->acceleration.x = turnAmount;
                if (1024 < turnAmount) {
                    motion->acceleration.x = 1024;
                }
                motion->acceleration.x = motion->acceleration.x - ANGLE_90 + self->moveHeading;
            }
            self->phase = 1;
            if (self->position.components.y.parts.units > self->spawn.values.spawnValue) {
                self->travelHeadingData.timer = -2;
            } else {
                self->travelHeadingData.timer = 2;
            }
        case 1:
            motion->acceleration.y = 4;
            self->position.components.y.parts.units += self->travelHeadingData.riseStep;
            if (self->travelHeadingData.riseStep > 0) {
                if (self->position.components.y.parts.units > self->spawn.values.spawnValue) {
                    self->position.components.y.parts.units = self->spawn.values.spawnValue;
                    --motion->acceleration.y;
                }
            } else if (self->position.components.y.parts.units < self->spawn.values.spawnValue) {
                self->position.components.y.parts.units = self->spawn.values.spawnValue;
                --motion->acceleration.y;
            }
            turnLeft = TurnEntityToward((EntityBody *)self, motion->acceleration.x, 64);
            if (turnLeft == 0) {
                --motion->acceleration.y;
            }
            if ((uint16_t)motion->acceleration.z < 320) {
                motion->acceleration.z += 8;
            } else {
                --motion->acceleration.y;
                motion->acceleration.z = 320;
            }
            if (motion->scaleOffset < 0) {
                motion->scaleOffset += 8;
            } else {
                --motion->acceleration.y;
                motion->scaleOffset = 0;
            }
            Juunid_UpdateScale(self);
            if (motion->acceleration.y == 0) {
                if ((self->rotation.heading & ANGLE_MASK) != (self->moveHeading & ANGLE_MASK)) {
                    motion->acceleration.x = motion->pitchSpeed / 48 + 1;
                    if (motion->behaviorFlags & JUUNID_PLAYER_AHEAD)
                        self->phase = 3;
                    else
                        self->phase = 4;
                } else {
                    self->phase = 2;
                }
                self->travelHeadingData.timer = 32;
                PlaySoundAt(SOUND_JUUNID_ROLL, &self->position.coordinates);
                motion->acceleration.y = 64;
            }
            break;
        case 2:
            if (motion->pitchSpeed <= 768) {
                if (motion->behaviorFlags & JUUNID_PLAYER_AHEAD)
                    self->phase = 3;
                else
                    self->phase = 4;
                motion->acceleration.x = 16;
            }
            break;
        case 3:
            self->rotation.heading += 64;
            --motion->acceleration.x;
            if (motion->acceleration.x == 0) {
                self->phase = 2;
                self->moveHeading = (self->moveHeading + ANGLE_90) & ANGLE_MASK;
                self->rotation.heading = self->moveHeading;
                motion->pitchSpeed = 2048;
            }
            break;
        case 4:
            self->rotation.heading -= 64;
            --motion->acceleration.x;
            if (motion->acceleration.x == 0) {
                self->phase = 2;
                self->moveHeading = (self->moveHeading - ANGLE_90) & ANGLE_MASK;
                self->rotation.heading = self->moveHeading;
                motion->pitchSpeed = 2048;
            }
            break;
        default:
            break;
    }
    if (self->velocity.x < 384) {
        self->velocity.x += self->travelHeadingData.timer;
    }
    self->rotation.roll -= self->velocity.x;
    if (self->phase > 1) {
        distanceLeft = motion->pitchSpeed;
        if (distanceLeft < 48) {
            self->velocity.z = -(distanceLeft << 4);
            motion->pitchSpeed = 0;
        } else {
            motion->pitchSpeed = distanceLeft - 48;
            self->velocity.z = -768;
        }
        MovePositionAtHeading(&self->position.coordinates, self->moveHeading, 0, 0, self->velocity.z);
        --motion->acceleration.y;
        if (motion->acceleration.y == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}
