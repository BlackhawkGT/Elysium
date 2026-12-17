#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "inmii_steps.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scene_objects.h"
#include "sera.h"
#include "struct_copies.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800EF54C */
uint32_t Inmii_MoveAndBounceOffFloor(Actor *self, uint32_t heading)
{
    if ((INMII_DATA(self)->contact & 1) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z = self->velocity.z >> 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EF1D0 */
void Inmii_RunStep(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    if ((INMII_DATA(self)->status & INMII_IGNORES_HITS) == 0) {
        Inmii_TakeDamage(self);
    }
    g_inmiiWalkSteps[self->step](self);
    if (((signed char)self->animationPose == 0) || ((signed char)self->animationPose == 10)) {
        PlaySoundAt(SOUND_INMII_STEP, &self->position.coordinates);
    }
}

/* 0x800EF254 */
void Inmii_StartWalking(Actor *self)
{
    InmiiData *data = INMII_DATA(self);
    Inmii_StartMovingWithMotion1(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EF294 */
void Inmii_StartMovingWithMotion1(Actor *self)
{
    self->animation = 1;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -512;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800EF2C8 */
void Inmii_EmergeFromWall(Actor *self)
{
    int collision;
    InmiiData *data = INMII_DATA(self);
    if (self->phase == 0) {
        data->status = -0x72;
        self->phase = 1;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    collision = TestEntityMapCollision(self);
    if (0 <= collision) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF338 */
void Inmii_Walk(Actor *self)
{
    uint32_t hit;
    InmiiData *data = INMII_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    hit = Inmii_TestCollision(self);
    if ((hit != 0) && (self->airborne = 1, (data->status & 8) == 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->contact & 4) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF3E4 */
void Inmii_WalkAwayAndVanish(Actor *self)
{
    InmiiData *data = INMII_DATA(self);
    if (self->phase == 0) {
        data->status = -0x72;
        self->phase = 1;
        self->animation = 1;
        data->timer = 10;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    data->timer--;
    if (data->timer == 0) {
        RemoveActor(self);
    }
}

/* 0x800EF470 */
void Inmii_Fall(Actor *self)
{
    uint32_t moveResult;
    int result;
    InmiiData *data = INMII_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0xc;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            moveResult = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((int)moveResult < 0) {
                self->position.coordinates = self->previousPosition;
            }
            result = ReflectAnglesOnCollision(&self->rotation, moveResult);
            if (result != 0) {
                data->contact |= 1;
            }
            result = Inmii_MoveAndBounceOffFloor(self, (int)self->rotation.heading);
            if (result != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EF85C */
uint32_t Inmii_TestCollision(Actor *self)
{
    int result;
    uint32_t zoneHit;
    InmiiData *data = INMII_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        data->contact |= 4;
    }
    result = FindAreaZone(&self->position.coordinates);
    if (result != 0) {
        zoneHit = CollideEntityWithAreaZone((struct EntityBody *)self, result);
        if ((zoneHit & COLLISION_WALL) != 0) {
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800EEEE4 */
void UpdateInmii(Actor *self)
{
    InmiiData *data;
    EntityStats *stats;
    void *bodyPosition;
    int flags;
    uint32_t noLockOn;
    self->previousAnimation = self->animation;
    data = INMII_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_inmiiStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        stats = g_entityStats[self->type];
        flags = (signed char)data->status;
        bodyPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((flags & INMII_NO_HIT_SPHERE) == 0) {
            noLockOn = ((flags & INMII_NO_LOCK_ON) != 0) << 19;
            if (self->state != 2) {
                AddHitSphere(bodyPosition, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             stats->contactDamage | (HIT_BODY | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(bodyPosition, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             HIT_TOUCH);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}
