#include "map_collision_work.h"
#include "ps1_libgte.h"

#include "ps1_libc.h"
#include "angles.h"
#include "collision_angles.h"
#include "collision_functions.h"
#include "game_functions.h"
#include "entity.h"
#include "entity_pair_collision.h"
#include "collision_test.h"
#include "collision_resolution.h"
#include "player_struct.h"
#include "struct_copies.h"

/* 0x800B34A0 */
int MoveEntityWithMapCollision(EntityBody *entity)
{
    uint32_t collisionGroup;
    collisionGroup = GetEntityCollisionGroup(entity->index);
    return ResolveEntityMapCollision(entity, collisionGroup);
}

/* 0x800B31F4 */
int ReflectAnglesOnCollision(EntityRotation *angles, uint32_t collision)
{
    int hitFloor;
    hitFloor = 0;
    if ((collision & COLLISION_WALL_X) != 0 && (collision & COLLISION_WALL_Z) != 0) {
        if ((collision & COLLISION_WALL_PLUS_X) != 0) {
            if ((collision & COLLISION_WALL_PLUS_Z) != 0)
                angles->heading = (ANGLE_270 - angles->heading) & ANGLE_MASK;
            else
                angles->heading = (ANGLE_90 - angles->heading) & ANGLE_MASK;
        } else {
            if ((collision & COLLISION_WALL_PLUS_Z) != 0)
                angles->heading = (ANGLE_90 - angles->heading) & ANGLE_MASK;
            else
                angles->heading = (ANGLE_270 - angles->heading) & ANGLE_MASK;
        }
    } else {
        if ((collision & COLLISION_WALL_X) != 0) {
            angles->heading = (ANGLE_360 - angles->heading) & ANGLE_MASK;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            angles->heading = (ANGLE_180 - angles->heading) & ANGLE_MASK;
        }
    }
    if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        angles->pitch = (ANGLE_360 - angles->pitch) & ANGLE_MASK;
        if ((collision & COLLISION_FLOOR) != 0) {
            hitFloor = 1;
        }
    }
    return hitFloor;
}

/* 0x800B8BD8 */
int ResolveEntityPlatformCollision(EntityBody *obstacle, EntityBody *entity, struct EntityBody *platform, int partIndex,
                                   uint32_t contactDamage, int mode)
{
    uint32_t collisionGroup;
    int result;
    int wasAirborne;
    MATRIX matrix;
    EntityPosition position;
    EntityPosition previousPosition;
    int movement[3];
    EntityPosition partPoint;
    EntityPosition previousPartPoint;
    EntityPosition platformMove;
    EntityPosition zero;
    SVECTOR angles;
    uint32_t floorHit;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    wasAirborne = entity->airborne;
    ResolveCollisionTriangle(obstacle, &partPoint, &previousPartPoint, partIndex);
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    collisionGroup = GetEntityCollisionGroup(entity->index);
    platformMove.x.value = partPoint.x.value - previousPartPoint.x.value;
    platformMove.y.value = partPoint.y.value - previousPartPoint.y.value;
    platformMove.z.value = partPoint.z.value - previousPartPoint.z.value;
    if (FindEntityShapeFloor(entity, obstacle, &partPoint, mode, collisionGroup) == 0) {
        if (entity->onEntity != 0 && platform == entity->groundEntity) {
            if (mode == 0) {
                angles.x = -entity->rotation.pitch;
                angles.y = -entity->rotation.heading;
                angles.z = -entity->rotation.roll;
                if (entity->index == 0) {
                    angles.x += ((Player *)entity)->rotationOffset.pitch;
                    angles.y += ((Player *)entity)->rotationOffset.heading;
                    angles.z += ((Player *)entity)->rotationOffset.roll;
                }
                RotMatrixYXZ(&angles, &matrix);
                zero.x.value = 0;
                zero.y.value = 0;
                zero.z.value = 0;
                TransformCollisionVector(&matrix, &platformMove, &zero);
            } else if (entity->index == 0) {
                angles.x = ((Player *)entity)->rotationOffset.pitch;
                angles.y = ((Player *)entity)->rotationOffset.heading;
                angles.z = ((Player *)entity)->rotationOffset.roll;
                RotMatrixYXZ(&angles, &matrix);
                zero.x.value = 0;
                zero.y.value = 0;
                zero.z.value = 0;
                TransformCollisionVector(&matrix, &platformMove, &zero);
            }
            if (entity->index == 0) {
                ((Player *)entity)->addedVelocity.x = platformMove.x.value >> 12;
                ((Player *)entity)->addedVelocity.z = platformMove.z.value >> 12;
                ((Player *)entity)->addedVelocity.y = platformMove.y.value >> 12;
            } else {
                entity->velocity.x += platformMove.x.value >> 12;
                entity->velocity.z += platformMove.z.value >> 12;
                if (entity->airborne != 0) {
                    entity->velocity.y += platformMove.y.value >> 12;
                } else {
                    entity->velocity.y += (platformMove.y.value >> 12) - 512;
                }
            }
            entity->onEntity = 0;
            entity->groundEntity = 0;
            return 0x4000;
        }
        return 0;
    }
    position = entity->position.coordinates;
    previousPosition = entity->previousPosition;
    movement[0] = position.x.value - previousPosition.x.value;
    movement[1] = position.y.value - previousPosition.y.value;
    movement[2] = position.z.value - previousPosition.z.value;
    g_collisionAirborne = entity->airborne;
    g_collisionOnPlatform = entity->onEntity;
    AddEntityMotionToPoint(obstacle, &partPoint, &previousPartPoint, &position, &previousPosition);
    result = PushOutOfEntityShapes(obstacle, &partPoint, &position, &previousPosition, mode, collisionGroup);
    if (result > 0) {
        if (((movement[0] == 0 || (platformMove.x.value ^ movement[0]) < 0) &&
             abs(movement[0]) + 0x80000 < ABS(platformMove.x.value - movement[0])) ||
            ((movement[1] == 0 || (platformMove.y.value ^ movement[1]) < 0) &&
             abs(movement[1]) + 0x80000 < ABS(platformMove.y.value - movement[1])) ||
            ((movement[2] == 0 || (platformMove.z.value ^ movement[2]) < 0) &&
             abs(movement[2]) + 0x80000 < ABS(platformMove.z.value - movement[2]))) {
            if (entity->index == 0 && g_collisionOnPlatform == 0) {
                ((Player *)entity)->bodyHit.hit.flags = contactDamage;
                *(uint32_t *)&((Player *)entity)->bodyHit.fromX = (uint32_t)obstacle->position.components.y.parts.units
                                                                      << 16 |
                                                                  (uint16_t)obstacle->position.components.x.parts.units;
                *(uint32_t *)&((Player *)entity)->bodyHit.fromZ = (uint16_t)obstacle->position.components.z.parts.units;
            }
        }
        if (g_collisionAirborne == 0 && g_collisionOnPlatform != 0) {
            entity->airborne = g_collisionAirborne;
            entity->onEntity = g_collisionOnPlatform;
            entity->groundEntity = platform;
        }
        entity->position.components.x.value = position.x.value;
        entity->position.components.z.value = position.z.value;
    } else {
        result = 0;
    }
    floorHit = FindEntityShapeFloor(entity, obstacle, &partPoint, mode, collisionGroup);
    if ((floorHit & 0xffff) != 0) {
        if (entity->position.components.y.value >=
                (int)((floorHit & 0xffff0000) - ((uint32_t)(entity->collisionShape->maxY + 48) << 16)) &&
#if MML2_REGION_JP
            entity->position.components.y.value <=
                (int)((floorHit & 0xffff0000) - ((uint32_t)(entity->collisionShape->minY - 48) << 16)) &&
#else
            entity->position.components.y.value <=
                (int)((floorHit & 0xffff0000) - ((uint32_t)(entity->collisionShape->maxY - 48) << 16)) &&
#endif
            entity->airborne == 0) {
            entity->position.components.y.value =
                (floorHit & 0xffff0000) - ((uint32_t)entity->collisionShape->maxY << 16);
            entity->onEntity = 1;
            entity->groundEntity = platform;
        } else {
            entity->position.components.y.value = position.y.value;
        }
    } else {
        entity->position.components.y.value = position.y.value;
        if (entity->onEntity != 0) {
            entity->airborne = wasAirborne;
            entity->onEntity = 0;
            entity->groundEntity = 0;
        }
    }
    return result;
}

/* 0x800B91B4 */
uint32_t TestCollisionPair(EntityBody *obstacle, EntityBody *entity, uint32_t partIndex, int mode)
{
    /* Dead code - this stack space is never used. */
    uint8_t unusedLower[32];
    uint32_t collisionGroup;
    uint32_t hit;
    EntityPosition *pos;
    EntityPosition newPosition;
    EntityPosition oldPosition;
    EntityPosition partPoint;
    EntityPosition previousPartPoint;
    /* Dead code - this stack space is never used. */
    uint8_t unusedUpper[16];
    ResolveCollisionTriangle(obstacle, &partPoint, &previousPartPoint, partIndex);
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    collisionGroup = GetEntityCollisionGroup(entity->index);
    if (FindEntityShapeFloor(entity, obstacle, &partPoint, mode, collisionGroup) != 0) {
        pos = &entity->position.coordinates;
        newPosition = *pos;
        oldPosition = entity->previousPosition;
        g_collisionAirborne = entity->airborne;
        g_collisionOnPlatform = entity->onEntity;
        AddEntityMotionToPoint(obstacle, &partPoint, &previousPartPoint, &newPosition, &oldPosition);
        hit = PushOutOfEntityShapes(obstacle, &partPoint, &newPosition, &oldPosition, mode, collisionGroup);
        if (hit != 0) {
            pos->x.value = newPosition.x.value;
            entity->position.components.z.value = newPosition.z.value;
            entity->position.components.y.value = newPosition.y.value;
        }
    } else {
        hit = 0;
    }
    return hit;
}
