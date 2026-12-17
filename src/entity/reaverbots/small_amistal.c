#include "ps1_libc.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "small_amistal.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effect_functions.h"
#include "common_model_functions.h"
#include "entity_dispatch.h"
#include "scene_entity_functions.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "rotating_ice_blade_functions.h"
#include <INLINE_C.H>
#include "entity_allocators.h"

/* 0x800F8D28 */
void SmallAmistal_LaunchForward(Model *self)
{
    if (!self->phase) {
        self->phase++;
        self->targetZData.countdown = 6;
    }
    --self->targetZData.countdown;
    if (!self->targetZData.countdown) {
        self->phase = 0;
        ++self->step;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
}

/* 0x800E76AC */
void WorldMapCursor_FollowCursor(Model *self)
{
    Model *owner;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        self->airborne = 0;
        self->onEntity = 0;
        self->touchedEntity = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->collisionShape = &g_worldMapCursorData.collisionShapes[self->variant];
        self->velocity.x = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->scale.z = 32;
        self->scale.y = 32;
        self->scale.x = 32;
        ENTITY_START_STATE(self, 1);
    }
    owner = GetEntityByHandle(((signed char)self->spawn.settings.spawnSetting));
    self->position.coordinates = owner->position.coordinates;
    *(EntityFacing *)&self->rotation = *(EntityFacing *)&owner->rotation;
    self->position.components.y.parts.units -= (uint16_t)(*(uint16_t *)&EFFECT_MODEL_DATA(owner)->extra.timer) >> 1;
    self->position.components.z.parts.units += EFFECT_MODEL_DATA(owner)->extra.timer;
}

/* 0x800F90B0 */
void SmallAmistal_Explode(Model *self)
{
    Model *explosion;
    if (self->step == 0) {
        self->targetZData.countdown = 3;
        self->flags ^= ENTITY_VISIBLE;
        self->step++;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 20;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x50;
            explosion->spawn.values.spawnValue2 = 10;
        }
    }
    --self->targetZData.countdown;
    if (self->targetZData.countdown == 0)
        ENTITY_START_STATE(self, 3);
}

/* 0x800F8EB4 */
void SmallAmistal_ChasePlayer(Model *self)
{
    SmallAmistalData *data = SMALL_AMISTAL_DATA(self);
    int value;
    int vertical;
    --data->timer;
    if (data->timer < 0) {
        int height;
        data->timer = 90;
        value = rand();
        self->phase = ~self->phase;
        height = (value & 0x1f) + 10;
        if (self->phase != 0)
            height = -height;
        data->height = (int16_t)height;
    }
    value = self->position.components.y.parts.units + 100;
    vertical = ((EntityBody *)&g_player)->position.components.y.parts.units - value;
    vertical += data->height;
    vertical >>= 2;
    value = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, value, 16);
    MoveEntityLocal((struct EntityBody *)self, 0, vertical, -160);
    SmallAmistal_MoveWithCollision(self);
    if ((data->hit & HIT_DAMAGE) != 0) {
        ENTITY_START_STATE(self, 2);
        SmallAmistal_Explode(self);
        return;
    }
    SmallAmistal_AddHitSphere(self);
}

/* 0x800F8FC8 */
void SmallAmistal_AddHitSphere(Model *self)
{
    RecoveredShortVector3 position;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units - 20;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, HIT_RECORD_DATA(self), ((uint32_t)self->index << 24) | (HIT_COMPARE_STRENGTH | 0x40000a),
                 HIT_BODY);
    QueueCollisionBody(self);
}

/* 0x800F9030 */
void SmallAmistal_MoveWithCollision(Model *self)
{
    int zone;
    uint32_t collision;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (((int32_t)collision | ((int32_t)self->entityCollision)) < 0)
            self->position.coordinates = self->previousPosition;
    } else {
        zone = FindAreaZone(&self->position.coordinates);
        if (zone != 0)
            CollideEntityWithAreaZone((struct EntityBody *)self, zone);
    }
}

/* 0x800F917C */
void SmallAmistal_Despawn(Model *self)
{
    g_smallAmistalCount--;
    RemoveModel(self);
}

/* 0x800F8D94 */
void SmallAmistal_ScatterSideways(Model *self)
{
    int angle;
    PaddedShortVector velocity;
    if (self->phase == 0) {
        self->phase++;
        self->targetZData.countdown = 16;
        angle = (rand() & 0x9ff) + 768;
        angle &= ANGLE_MASK;
        velocity.x = (rcossin_tbl[angle * 2] * 200 / 16) >> 8;
        velocity.y = ((rcossin_tbl + 1)[angle * 2] * 200 / 16) >> 8;
        velocity.z = 0;
        *(PaddedShortVector *)&self->velocity = velocity;
    }
    if (--self->targetZData.countdown == 0) {
        self->phase = 0;
        self->step++;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, 0);
}

/* 0x800F8C24 */
void SmallAmistal_Init(Model *self)
{
    SmallAmistalData *data = (SmallAmistalData *)&self->data;
    if (AttachEntityModelVariant(self, 0) == 0) {
        RemoveModel(self);
        return;
    }
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_smallAmistalCollisionShape;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.y = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->flags |= ENTITY_VISIBLE;
    self->position.components.y.parts.units += 100;
    self->position.components.z.parts.units += 50;
    ZeroWordRange(data, &self->data.words[3]);
    data->hitX = self->position.components.x.parts.units;
    data->hitZ = self->position.components.z.parts.units;
    data->hit = 0;
}

extern ModelFunc g_smallAmistalSteps[];

/* 0x800F8CEC */
void SmallAmistal_RunStep(Model *self)
{
    ENTITY_HANDLER(self, g_smallAmistalSteps, step)(self);
}

extern void (*g_smallAmistalStates[])(Model *self);

/* 0x800F8BA0 */
void UpdateSmallAmistal(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_smallAmistalStates[self->state](self);
}
