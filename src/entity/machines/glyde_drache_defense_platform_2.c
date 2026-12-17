#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "glyde_drache_map_collision.h"
#include "collision_functions.h"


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

/* 0x80104E84 */
CollisionShape g_defensePlatformCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x80102804 */
CollisionShape g_glydeDracheSideCollisionShape = { -64, 64, -64, 64, -64, 64 };
