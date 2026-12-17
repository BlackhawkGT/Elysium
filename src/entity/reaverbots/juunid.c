#include "juunid_work.h"
#include "juunid_model_collision.h"
#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "juunid_dispatch.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "player.h"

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
