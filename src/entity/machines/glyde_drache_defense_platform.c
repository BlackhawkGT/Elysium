#include "angles.h"
#include "collision_shape.h"
#include "damaged_ship_smoke_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_drache_map_collision.h"
#include "glyde_drache_platform_init.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "rising_smoke_work_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "collision_functions.h"


/* 0x80104E84 */
CollisionShape g_defensePlatformCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x80102804 */
CollisionShape g_glydeDracheSideCollisionShape = { -64, 64, -64, 64, -64, 64 };

extern CollisionShape g_glydeDracheAceVariant2CollisionShape[2];

/* 0x80104E78 */
CollisionShape g_glydeDracheDefensePlatformCollisionShape = { -128, 128, -240, 240, -250, 250 };

/* 0x800F3D88 */
void GlydeDrache_WeaveAndSpawnRisingSmokeTrail(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int16_t *speed;
    Model *smoke;
    switch (self->phase) {
        case 0:
            self->phase = 1;
            data->legTimer = 20;
        case 1:
            GlydeDrache_TurnTowardAngle(self, 3584, 384, 16);
            if (!--data->legTimer) {
                data->legTimer = 40;
                self->phase = 2;
            }
            break;
        case 2:
            GlydeDrache_TurnTowardAngle(self, 1536, 384, 16);
            if (!--data->legTimer) {
                data->legTimer = 40;
                self->phase = 1;
            }
            break;
    }
    speed = &self->velocity.z;
    if (ApproachMagnitude(speed, self->acceleration.z, 512)) {
        *speed = -512;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *speed);
    if (!(data->legTimer & 1)) {
        smoke = CreateStageModel();
        if (smoke) {
            smoke->flags = 1;
            smoke->type = 3;
            smoke->variant = 0;
            smoke->spawnFlags |= 2;
            smoke->position.components.x.parts.units = self->position.components.x.parts.units;
            smoke->position.components.y.parts.units = self->position.components.y.parts.units;
            smoke->position.components.z.parts.units = self->position.components.z.parts.units;
            smoke->spawn.settings.spawnSetting = 0;
            smoke->spawn.settings.spawnSetting2 = 0;
            smoke->spawn.values.spawnValue2 = 4;
        }
    }
}

/* 0x800F8574 */
uint32_t GlydeDracheAce_TestMapCollision(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned result;
    unsigned leftResult;
    unsigned hits;
    EntityPosition left;
    EntityPosition right;
    PairedMotionVector side;
    hits = 0;
    result = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if (result & COLLISION_OFF_MAP) {
        hits = 0x10;
    }
    if ((int)result < 0) {
        hits |= 8;
        if ((data->moveFlags & GLYDE_DRACHE_NO_WALL_COLLISION) == 0 &&
            (ResolveEntityMapCollision((struct EntityBody *)self, 2) & COLLISION_WALL) != 0) {
            hits |= 1;
        }
    }
    leftResult = result = 0;
    if (data->status & GLYDE_DRACHE_CHECK_SIDES) {
        side = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + 128), 1024);
        left.x.parts.units = self->position.components.x.parts.units + side.x;
        left.y.parts.units = self->position.components.y.parts.units;
        left.z.parts.units = self->position.components.z.parts.units + side.z;
        leftResult = TestLineMapCollision(&left, &self->previousPosition, &g_glydeDracheSideCollisionShape, 2);
        side = MakeHeadingVectorXZ((int16_t)(self->rotation.heading - 128), 1024);
        right.x.parts.units = self->position.components.x.parts.units + side.x;
        right.y.parts.units = self->position.components.y.parts.units;
        right.z.parts.units = self->position.components.z.parts.units + side.z;
        result = TestLineMapCollision(&right, &self->previousPosition, &g_glydeDracheSideCollisionShape, 2);
    }
    if ((int)leftResult < 0 && (leftResult & COLLISION_OFF_MAP) == 0) {
        result = leftResult;
        hits |= 2;
    } else if ((int)result < 0 && (result & COLLISION_OFF_MAP) == 0) {
        hits |= 4;
    } else {
        result = GetEntityFloorHeight((struct EntityBody *)self);
    }
    if ((hits & 0x10) == 0 && (int)result < 14336) {
        self->mapCollision = result & 0xffff;
    }
    data->wallHits = hits;
    return 0;
}

/* 0x800F3E44 */
void GlydeDrache_DefensePlatform_FlyAway(Model *self)
{
    int16_t *forwardSpeed;
    int result;
    /* The target's fractional parts are whatever was left on the stack. */
    EntityPosition target = {0}; /* original stack */
    ResidualVector exitDirection;
    int distance;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    if (self->phase == 0) {
        self->spawn.settings.spawnSetting = 1;
        exitDirection = MakeHeadingVectorXZ((short)(self->spawn.settings.spawnSetting4 << 8) >> 4, -14336);
        self->travelHeadingData.targetX += exitDirection.x;
        self->targetZData.targetZ += exitDirection.z;
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    result = TurnTowardTargetSmoothly(self, &target, 512, 16);
    if (result == 0) {
        DecayTurnSpeed(self, 16);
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
    if (distance > 7168) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F4AA0 */
uint32_t GlydeDrache_DefensePlatform_TestMapCollision(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned result;
    unsigned leftResult;
    unsigned hits;
    EntityPosition left;
    EntityPosition right;
    PairedMotionVector side;
    hits = 0;
    result = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if (result & COLLISION_OFF_MAP) {
        hits = 0x10;
    }
    if ((int)result < 0) {
        hits |= 8;
        if ((data->moveFlags & GLYDE_DRACHE_NO_WALL_COLLISION) == 0 &&
            (ResolveEntityMapCollision((struct EntityBody *)self, 2) & COLLISION_WALL) != 0) {
            hits |= 1;
        }
    }
    leftResult = result = 0;
    if (data->status & GLYDE_DRACHE_CHECK_SIDES) {
        side = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + 128), 1024);
        left.x.parts.units = self->position.components.x.parts.units + side.x;
        left.y.parts.units = self->position.components.y.parts.units;
        left.z.parts.units = self->position.components.z.parts.units + side.z;
        leftResult = TestLineMapCollision(&left, &self->previousPosition, &g_defensePlatformCollisionShape, 2);
        side = MakeHeadingVectorXZ((int16_t)(self->rotation.heading - 128), 1024);
        right.x.parts.units = self->position.components.x.parts.units + side.x;
        right.y.parts.units = self->position.components.y.parts.units;
        right.z.parts.units = self->position.components.z.parts.units + side.z;
        result = TestLineMapCollision(&right, &self->previousPosition, &g_defensePlatformCollisionShape, 2);
    }
    if ((int)leftResult < 0 && (leftResult & COLLISION_OFF_MAP) == 0) {
        result = leftResult;
        hits |= 2;
    } else if ((int)result < 0 && (result & COLLISION_OFF_MAP) == 0) {
        hits |= 4;
    } else {
        result = GetEntityFloorHeight((struct EntityBody *)self);
    }
    if ((hits & 0x10) == 0 && (int)result < 7168) {
        self->mapCollision = result & 0xffff;
    }
    data->wallHits = hits;
    return 0;
}

/* 0x800F3288 */
void GlydeDrache_DefensePlatform_Init(Model *self)
{
    EntityStats *stats;
    unsigned life;
    EntityPosition target;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_glydeDracheDefensePlatformCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    if ((self->spawn.settings.spawnSetting & 0xf) == 0) {
        Player *player = &g_player;
        self->travelHeadingData.targetX = player->position.components.x.parts.units;
        self->targetZData.targetZ = player->position.components.z.parts.units;
    }
    target.x.value = (int32_t)self->travelHeadingData.targetX << 16;
    target.z.value = (int32_t)self->targetZData.targetZ << 16;
    self->spawn.settings.spawnSetting4 = (uint32_t)GetHeadingTo(&target, &self->position.coordinates) >> 4;
    self->mapCollision = self->position.components.y.parts.units + 1200;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F5784 */
void GlydeDrache_DefensePlatform_Variant1_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int life;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    life = g_entityVariantStats[self->type][1].life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheDefensePlatformVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F9348 */
void GlydeDracheAce_Variant2_InitAndRaiseDust(Model *self)
{
    int i;
    Model *smoke;
    int angle;
    int randomAngle;
    int distance;
    ResidualVector drift;
    i = 0;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->collisionShape = g_glydeDracheAceVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(int *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    do {
        smoke = CreateStageModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->spawnFlags |= 2;
            smoke->type = 3;
            smoke->variant = 0x10;
            smoke->position = self->position;
            smoke->position.components.y.parts.units = GetEntityFloorHeight(self) - 10;
            randomAngle = (rand() & 0x3ff) + ANGLE_45;
            angle = self->rotation.heading + randomAngle;
            if ((rand() & 1) != 0) {
                angle ^= ANGLE_180;
            }
            smoke->rotation.heading = angle;
            MoveEntityLocal((struct EntityBody *)smoke, 0, 0, -1280);
            if ((rand() & 1) != 0) {
                smoke->variant = 0x11;
                distance = (rand() & 0x1f) + 48;
                drift = MakeHeadingVectorXZ((short)angle, distance);
            } else {
                distance = (rand() & 0x3f) + 64;
                drift = MakeHeadingVectorXZ((short)angle, distance);
            }
            smoke->spawn.settings.spawnSetting = (uint16_t)drift.x >> 2;
            smoke->spawn.settings.spawnSetting2 = (uint16_t)drift.z >> 2;
            smoke->spawn.values.spawnValue2 = 0;
            smoke->position.components.x.value <<= 1;
            smoke->position.components.y.value <<= 1;
            smoke->position.components.z.value <<= 1;
        }
        i++;
    } while (i < 16);
}
