#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "inmii_steps.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_event_helpers.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"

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

/* 0x800EF0A8 */
void Inmii_Init(Actor *self)
{
    InmiiData *data = (InmiiData *)&self->data;
    EntityStats *stats;
    int life;
    int modelAttached;
    Unit *unit;
    modelAttached = AttachEntityModelDefault(self);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->collisionShape = &g_inmiiCollisionShape;
    self->extraCollisionShapes = g_inmiiExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 1);
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 6;
        unit->variant = 1;
        unit->spawnFlags |= 6;
        unit->phase = 16;
        unit->subPhase = 0;
        unit->position.x = 0;
        unit->position.y = 0;
        unit->position.z = -70;
        unit->extra.part = 0;
        unit->spawn.owner = (EntityBody *)self;
    }
}

/* 0x80107A84 */
CollisionShape g_inmiiCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EF5DC */
void Inmii_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short deathTimer;
    Model *explosion;
    InmiiData *data = INMII_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->deathTimerData.deathTimer = 20;
        } else {
            data->deathTimerData.deathTimer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 2;
        CountEnemyDefeat();
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->deathTimerData.deathTimer;
        }
    }
    if ((data->deathTimerData.deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->deathTimerData.deathTimer < 5) {
        data->status |= INMII_NO_LOCK_ON;
    }
    deathTimer = data->deathTimerData.deathTimer - 1;
    data->deathTimerData.deathTimer = deathTimer;
    if (deathTimer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Inmii_TestCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800EF7CC */
uint32_t Inmii_TakeDamage(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    InmiiData *data = INMII_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->hitHeadingCopy = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}
