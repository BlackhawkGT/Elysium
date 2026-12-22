#include "angles.h"
#include "animation_playback.h"
#include "collision_angles.h"
#include "collision_cell_tests.h"
#include "collision_functions.h"
#include "collision_links.h"
#include "collision_shape.h"
#include "collision_test.h"
#include "common_unit_work.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_model_parts.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gauges.h"
#include "geetz_wingtip_trail_work.h"
#include "item_ids.h"
#include "libgpu.h"
#include "libgte.h"
#include "lock_on_reticle.h"
#include "map_cell_grid.h"
#include "map_cell_list.h"
#include "map_collision_ahead.h"
#include "map_collision_sweep.h"
#include "map_collision_work.h"
#include "map_piece.h"
#include "map_trigger_search.h"
#include "math_macros.h"
#include "model_map_hits.h"
#include "model_matrix_work.h"
#include "model_part_group.h"
#include "model_part_transform_views.h"
#include "models_props.h"
#include "packet_tags.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include <INLINE_C.H>

/* 0x800B9D00 */
void ClearCollisionLinkIfOwned(void *owner, EntityBody *entity)
{
    if (entity->onEntity != 0 && owner == entity->groundEntity) {
        entity->onEntity = 0;
        entity->groundEntity = 0;
    }
}

/* 0x800B9D30 */
void MoveRiderWithPlatform(EntityBody *rider, EntityBody *platform)
{
    MATRIX mat;
    EntityPosition cur;
    EntityPosition pos;
    EntityPosition org;
    SVECTOR rot;
    SVECTOR neg;
    if (platform->index < UNIT_FIRST_INDEX) {
        cur = rider->position.coordinates;
        pos = platform->position.coordinates;
        org = platform->previousPosition;
        if ((platform->rotation.pitch & ANGLE_MASK) != 0 || (platform->rotation.heading & ANGLE_MASK) != 0) {
            neg.x = -platform->previousRotation.pitch;
            neg.y = -platform->previousRotation.heading;
            neg.z = -platform->previousRotation.roll;
            RotMatrixZXY(&neg, &mat);
            TransformCollisionVector(&mat, &cur, &org);
            rot.x = platform->rotation.pitch;
            rot.y = platform->rotation.heading;
            rot.z = platform->rotation.roll;
            RotMatrixYXZ(&rot, &mat);
            TransformCollisionVector(&mat, &cur, &org);
        }
        rider->position.components.x.value = cur.x.value + pos.x.value - org.x.value;
        rider->position.components.y.value = cur.y.value + pos.y.value - org.y.value;
        rider->position.components.z.value = cur.z.value + pos.z.value - org.z.value;
        rider->rotation.heading += platform->rotation.heading - platform->previousRotation.heading;
    }
}

/* 0x800B5584 */
int CollideWithCellShape01(short *box, int shapeType)
{
    int x0;
    int x1;
    int z0;
    int z1;
    int dx;
    if (shapeType == 0x1c && g_eventSceneFlags != 0 && IsGameFlagSet(FLAG_SCENE_COLLIDES_WITH_SHAPE_1C) == 0) {
        return 0;
    }
    box[0] -= g_collisionShape.maxX;
    x0 = box[0];
    box[1] -= g_collisionShape.minX;
    x1 = box[1];
    box[4] -= g_collisionShape.maxZ;
    z0 = box[4];
    box[5] -= g_collisionShape.minZ;
    z1 = box[5];
    if (g_collisionPoint.x > x0 && g_collisionPoint.x < x1 && g_collisionPoint.z > z0 && g_collisionPoint.z < z1) {
        g_collisionWallMin.x = x0;
        g_collisionWallMax.x = x1;
        g_collisionWallMin.z = z0;
        g_collisionWallMax.z = z1;
        shapeType = 0;
        if (g_collisionPoint.x <
            x0 + (int32_t)((uint32_t)(g_collisionPoint.z - z0) * (uint32_t)(x1 - x0)) / (z1 - z0)) {
            shapeType = 2;
        }
        if (g_collisionPoint.x <
            x0 + (int32_t)((uint32_t)(z1 - g_collisionPoint.z) * (uint32_t)(x1 - x0)) / (z1 - z0)) {
            shapeType |= 1;
        }
        return shapeType + 1;
    }
    return 0;
}

/* 0x800B9EC0 */
void AddEntityMotionToPoint(EntityBody *entity, EntityPosition *a, EntityPosition *b, EntityPosition *c,
                            EntityPosition *out)
{
    MATRIX matrix;
    EntityPosition rotated;
    SVECTOR rot;
    SVECTOR neg;

    out->x.value += a->x.value - b->x.value;
    out->y.value += a->y.value - b->y.value;
    out->z.value += a->z.value - b->z.value;
    if ((entity->rotation.pitch | entity->rotation.heading) & ANGLE_MASK) {
        neg.x = -entity->previousRotation.pitch & ANGLE_MASK;
        neg.y = -entity->previousRotation.heading & ANGLE_MASK;
        neg.z = -entity->previousRotation.roll & ANGLE_MASK;
        rot.x = entity->rotation.pitch & ANGLE_MASK;
        rot.y = entity->rotation.heading & ANGLE_MASK;
        rot.z = entity->rotation.roll & ANGLE_MASK;
        if (neg.x != (-rot.x & ANGLE_MASK) || neg.y != (-rot.y & ANGLE_MASK) || neg.z != (-rot.z & ANGLE_MASK)) {
            rotated = *c;
            RotMatrixZXY(&neg, &matrix);
            TransformCollisionVector(&matrix, &rotated, a);
            RotMatrixYXZ(&rot, &matrix);
            TransformCollisionVector(&matrix, &rotated, a);
            out->x.value += rotated.x.value - c->x.value;
            out->y.value += rotated.y.value - c->y.value;
            out->z.value += rotated.z.value - c->z.value;
        }
    }
}

/* 0x800B60A4 */
uint32_t PushOutAgainstMoveDirection(short *position, short *previousPosition, uint32_t pushOptions)
{
    short push[4];
    short pushSize[4];
    uint32_t xFree, zFree, yFree;
    short *pushPointer;
    if (g_collisionMove.x >= 0) {
        push[0] = g_collisionWallMin.x - position[0];
    } else {
        push[0] = g_collisionWallMax.x - position[0];
    }
    if (g_collisionMove.z >= 0) {
        push[2] = g_collisionWallMin.z - position[2];
    } else {
        push[2] = g_collisionWallMax.z - position[2];
    }
    if ((g_collisionMove.y >= 0 || (pushOptions & 2)) && !(pushOptions & 0x80)) {
        push[1] = g_collisionWallMin.y - position[1];
    } else {
        push[1] = g_collisionWallMax.y - position[1];
    }
    pushSize[0] = push[0] < 0 ? -push[0] : push[0];
    pushSize[2] = push[2] < 0 ? -push[2] : push[2];
    pushSize[1] = push[1] < 0 ? -push[1] : push[1];
    if (g_collisionAgainstEntity == 0 && !(pushOptions & 0x80)) {
        pushSize[1] -= 24;
        if (pushSize[1] < 0) {
            pushSize[1] = 0;
        }
    }
    xFree = (pushOptions & 0x10) ? IsXMoveFree(push) : IsXStepWithinLimitAndFree(push);
    zFree = (pushOptions & 0x20) ? IsZMoveFree((struct ShortVector *)push) : IsZStepWithinLimitAndFree(push);
    yFree = (pushOptions & 0x40) ? IsVerticalMoveUnblockedWithMargin((struct ShortVector *)push)
                                 : (IsVerticalMoveUnblocked((struct ShortVector *)push) & pushOptions);
    if ((xFree | zFree) == 0) {
        if (yFree != 0 && ((pushOptions & 0x40) || g_collisionMove.y != 0)) {
            goto moveY;
        }
        /* PushOutByNearestFace only tests the low bits of pushOptions. */
        return PushOutByNearestFace(position, previousPosition, pushOptions);
    }
    if (xFree == 0) {
        if (yFree != 0 && pushSize[1] <= pushSize[2]) {
            goto moveY;
        }
        pushPointer = push;
        position[2] += push[2];
        goto moveZ;
    }
    if (zFree == 0) {
        if (yFree != 0 && pushSize[1] <= pushSize[0]) {
            goto moveY;
        }
        pushPointer = push;
        position[0] += push[0];
    moveX:
        SetCollisionSideFlagsX(pushPointer);
        return 0;
    }
    if (yFree != 0 && pushSize[1] <= (pushSize[0] < pushSize[2] ? pushSize[0] : pushSize[2])) {
        goto moveY;
    }
    if (pushSize[0] < pushSize[2]) {
        pushPointer = push;
        position[0] += push[0];
        g_collisionPushBack.x = -push[0];
        goto moveX;
    }
    pushPointer = push;
    position[2] += push[2];
    g_collisionPushBack.z = -push[2];
moveZ:
    SetCollisionSideFlagsZ((struct ShortVector *)pushPointer);
    return 0;
moveY:
    position[1] += push[1];
    g_collisionPushBack.y = -push[1];
    SetCollisionSideFlagsY((struct ShortVector *)push);
    return 1;
}

typedef struct FacePushPoint {
    short x, y, z, pad;
} FacePushPoint;

#define COLLISION_PUSHED_POS_X 0x01u
#define COLLISION_PUSHED_NEG_X 0x02u
#define COLLISION_PUSHED_POS_Z 0x04u
#define COLLISION_PUSHED_NEG_Z 0x08u
#define COLLISION_PUSHED_X 0x03u
#define COLLISION_PUSHED_Z 0x0cu
#define COLLISION_PUSHED_Y 0x30u
/* 0x800B6AB0 */
int PushOutByNearestFace(short *position, short *previousPosition, uint32_t pushOptions)
{
    FacePushPoint push;
    int pushLow;
    int pushHigh;
    int y;
    int minY;
    int lowY;
    int highY;
    pushLow = g_collisionWallMin.x - position[0];
    pushHigh = g_collisionWallMax.x - position[0];
    if (ABS(pushLow) < ABS(pushHigh)) {
        push.x = pushLow;
    } else {
        push.x = pushHigh;
    }
    pushLow = g_collisionWallMin.z - position[2];
    pushHigh = g_collisionWallMax.z - position[2];
    if (ABS(pushLow) < ABS(pushHigh)) {
        push.z = pushLow;
    } else {
        push.z = pushHigh;
    }
    minY = g_collisionWallMin.y;
    y = position[1];
    lowY = minY - y;
    highY = g_collisionWallMax.y - y;
    if (pushOptions & 0x82) {
        if (pushOptions & 2) {
            push.y = lowY;
        } else {
            push.y = highY;
        }
    } else {
        if (ABS(minY - y) < ABS(g_collisionWallMax.y - y)) {
            push.y = lowY;
        } else {
            push.y = highY;
        }
    }
    if (pushOptions & 1) {
        if (ABS(push.y) < (ABS(push.x) < ABS(push.z) ? ABS(push.x) : ABS(push.z)) &&
            !(g_collisionPushedSides & COLLISION_PUSHED_Y)) {
            position[1] += push.y;
            previousPosition[1] += push.y;
            g_collisionPushBackY = -push.y;
            SetCollisionSideFlagsY((struct ShortVector *)&push);
            return 1;
        }
    }
    if (ABS(push.x) <= ABS(push.z) && !(g_collisionPushedSides & COLLISION_PUSHED_X)) {
        goto moveX;
    }
    if (ABS(push.x) >= ABS(push.z) && !(g_collisionPushedSides & COLLISION_PUSHED_Z)) {
        goto moveZ;
    }
    if (((push.z > 0 && (g_collisionPushedSides & COLLISION_PUSHED_POS_Z)) ||
         (push.z < 0 && (g_collisionPushedSides & COLLISION_PUSHED_NEG_Z))) &&
        !(g_collisionPushedSides & COLLISION_PUSHED_X)) {
        goto moveX;
    }
    if (((push.x > 0 && (g_collisionPushedSides & COLLISION_PUSHED_POS_X)) ||
         (push.x < 0 && (g_collisionPushedSides & COLLISION_PUSHED_NEG_X))) &&
        !(g_collisionPushedSides & COLLISION_PUSHED_Z)) {
        goto moveZ;
    }
    if (ABS(push.x) < ABS(push.z)) {
    moveX:
        position[0] += push.x;
        previousPosition[0] += push.x;
        SetCollisionSideFlagsX((short *)&push);
        return 0;
    }
moveZ:
    position[2] += push.z;
    previousPosition[2] += push.z;
    SetCollisionSideFlagsZ((struct ShortVector *)&push);
    return 0;
}

/* 0x800BA138 */
void ResolveCollisionTriangle(EntityBody *entity, EntityPosition *point, EntityPosition *previousPoint,
                              uint32_t partIndex)
{
    uint32_t pool;
    ModelPartGroup *modelPartGroup;
    if ((int)partIndex >= 0) {
        pool = GetEntityPool(entity->index);
        switch (pool) {
            case 0:
                point->x.value = ((Player *)entity)->partPositions[partIndex].x << 16;
                point->y.value = ((Player *)entity)->partPositions[partIndex].y << 16;
                point->z.value = ((Player *)entity)->partPositions[partIndex].z << 16;
                break;
            case 0x20:
                modelPartGroup = GetModelPartGroup(entity, partIndex);
                partIndex = (int)partIndex % 4;
                point->x.value = modelPartGroup->positions[partIndex].x << 16;
                point->y.value = modelPartGroup->positions[partIndex].y << 16;
                point->z.value = modelPartGroup->positions[partIndex].z << 16;
                break;
            default:
                goto copyEntityPosition;
        }
        goto relativePosition;
    }
copyEntityPosition:
    *point = entity->position.coordinates;
    *previousPoint = entity->previousPosition;
    return;
relativePosition:
    previousPoint->x.value =
        entity->previousPosition.x.value + ((uint32_t)point->x.value - entity->position.components.x.value);
    previousPoint->y.value =
        entity->previousPosition.y.value + ((uint32_t)point->y.value - entity->position.components.y.value);
    previousPoint->z.value =
        entity->previousPosition.z.value + ((uint32_t)point->z.value - entity->position.components.z.value);
}

/* 0x800B8958 */
uint32_t IsDoorEnabled(AreaDoor *door)
{
    if (IsGameFlagSet(FLAG_ALL_DOORS_DISABLED) || IsGameFlagSet(FLAG_DOOR_DISABLED(door->id & 0x1f))) {
        return 0;
    }
    return 1;
}

/* 0x800B7490 */
void SetCollisionSideFlagsX(short *push)
{
    uint8_t *pushedSides = &g_collisionPushedSides;
    if ((*pushedSides & COLLISION_PUSHED_X) != 0) {
        g_collisionAppliedPushX = 0;
    }
    if (*push > 0) {
        *pushedSides = COLLISION_PUSHED_POS_X;
        return;
    }
    *pushedSides = COLLISION_PUSHED_NEG_X;
}

/* 0x800B74D8 */
void SetCollisionSideFlagsZ(ShortVector *push)
{
    uint8_t *pushedSides = &g_collisionPushedSides;
    if ((*pushedSides & COLLISION_PUSHED_Z) != 0) {
        g_collisionAppliedPushZ = 0;
    }
    if (push->z > 0) {
        *pushedSides = COLLISION_PUSHED_POS_Z;
        return;
    }
    *pushedSides = COLLISION_PUSHED_NEG_Z;
}

/* 0x800B7520 */
void SetCollisionSideFlagsY(ShortVector *push)
{
    if (push->y > 0) {
        g_collisionPushedSides = 0x10;
        return;
    }
    g_collisionPushedSides = 0x20;
}

/* 0x800B7798 */
uint32_t GetEntityCollisionGroup(uint8_t entityIndex)
{
    int entityPool;
    entityPool = GetEntityPool(entityIndex);
    switch (entityPool) {
        case 0:
            return 1;
        case 0x20:
            return 2;
        case 0x10:
            return 4;
        case 0x40:
            return 8;
        case 0x60:
            return 0xc;
        default:
            return 0xff;
    }
}

/* 0x800B34D8 */
int ResolveEntityMapCollision(EntityBody *entity, uint32_t collisionGroups)
{
    EntityPosition *previousPosition;
    EntityPosition *position;
    int hitSides;
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    previousPosition = &entity->previousPosition;
    position = &entity->position.coordinates;
    hitSides = SweepBoxAgainstMapCells(position, previousPosition, (signed char)entity->airborne, collisionGroups);
    if (hitSides != 0) {
        if (hitSides > 0) {
            if ((hitSides & 0x300) != 0) {
                position->x.value = (uint32_t)g_collisionPoint.x << 16;
            }
            if ((hitSides & 0xc00) != 0) {
                entity->position.components.z.value = (uint32_t)g_collisionPoint.z << 16;
            }
            if ((hitSides & 0x3000) != 0) {
                entity->position.components.y.value = (uint32_t)g_collisionPoint.y << 16;
            }
            if ((signed char)entity->airborne != 2 && (hitSides & COLLISION_FLOOR) != 0) {
                entity->airborne = g_collisionAirborne;
            }
        } else {
            if (collisionGroups == 1) {
                entity->velocity.z = 0;
                entity->position.components.x.value = entity->previousPosition.x.value;
                entity->position.components.z.value = entity->previousPosition.z.value;
                entity->velocity.x = 0;
                /* The US version keeps the player's height while skating. */
                if ((signed char)entity->airborne != 0
#if !MML2_REGION_JP
                    && (signed char)((Player *)entity)->skating == 0
#endif
                ) {
                    entity->airborne = 0;
                    entity->position.components.y.value = entity->previousPosition.y.value;
                    entity->velocity.y = 0;
                }
            } else {
                entity->position.coordinates = entity->previousPosition;
            }
        }
    }
    return hitSides;
}

/* 0x800B33D4 */
uint32_t ReflectAnglesBySideFlags(EntityRotation *angles, uint32_t hitSides)
{
    uint32_t side;
    short heading;
    side = hitSides & 7;
    heading = angles->heading & ANGLE_MASK;
    if ((hitSides & 0x3000) == 0) {
        if ((side == 1 && heading < ANGLE_180) || (side == 2 && heading > ANGLE_180)) {
            angles->heading = (ANGLE_360 - angles->heading) & ANGLE_MASK;
        }
        if ((side == 3 && (heading < ANGLE_90 || heading > ANGLE_270)) ||
            (side == 4 && (uint32_t)(heading - (ANGLE_90 + 1)) < (ANGLE_270 - ANGLE_90 - 1))) {
            angles->heading = (ANGLE_180 - angles->heading) & ANGLE_MASK;
        }
        return 0;
    }
    angles->pitch = (ANGLE_360 - angles->pitch) & ANGLE_MASK;
    return (int32_t)(hitSides & 0x1000) > 0;
}

/* 0x800B32BC */
uint32_t ReflectHeadingOnCollision(EntityRotation *angles, uint32_t hitSides)
{
    uint32_t hitFloor;
    short pitch;
    hitFloor = 0;
    if ((hitSides & 0x300) != 0 && (hitSides & 0xc00) != 0) {
        if ((hitSides & 0x100) != 0) {
            if ((hitSides & 0x400) != 0) {
                angles->heading = ANGLE_270 - angles->heading & ANGLE_MASK;
            } else {
                angles->heading = ANGLE_90 - angles->heading & ANGLE_MASK;
            }
        } else if ((hitSides & 0x400) != 0) {
            angles->heading = ANGLE_90 - angles->heading & ANGLE_MASK;
        } else {
            angles->heading = ANGLE_270 - angles->heading & ANGLE_MASK;
        }
    } else {
        if ((hitSides & 0x300) != 0) {
            angles->heading = (ANGLE_360 - angles->heading) & ANGLE_MASK;
        }
        if ((hitSides & 0xc00) != 0) {
            angles->heading = ANGLE_180 - angles->heading & ANGLE_MASK;
        }
    }
    if ((hitSides & 0x3000) != 0) {
        /* Takes the low 12 bits of pitch as a signed angle. */
        pitch = (int16_t)((uint16_t)angles->pitch << 4) >> 4;
        if (((hitSides & 0x1000) != 0 && pitch > 0) || ((hitSides & 0x2000) != 0 && pitch < 0)) {
            angles->pitch = (ANGLE_360 - pitch) & ANGLE_MASK;
        } else {
            if (pitch > 0) {
                angles->pitch = -pitch - 128;
            } else {
                angles->pitch = -pitch + 128;
            }
        }
        if ((hitSides & 0x1000) != 0) {
            hitFloor = 1;
        }
    }
    return hitFloor;
}

#define COLLISION_PUSHED_POS_Y 0x10u
#define COLLISION_PUSHED_NEG_Y 0x20u

/* 0x800B6F10 */
uint32_t IsXStepWithinLimitAndFree(short *step)
{
    uint32_t blocked = 0;
    uint32_t canMove;
    if (g_collisionMove.x == 0 || ABS(g_collisionMove.x) < ABS(*step)) {
        blocked = 1;
    }
    canMove = blocked ^ 1;
    if (canMove != 0) {
        if (*step > 0) {
            if ((g_collisionPushedSides & COLLISION_PUSHED_NEG_X) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        } else {
            if ((g_collisionPushedSides & COLLISION_PUSHED_POS_X) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        }
    }
    return canMove;
}

/* 0x800B6FC4 */
uint32_t IsXMoveFree(short *step)
{
    uint32_t canMove;
    canMove = (g_collisionMove.x == 0 || *step == 0) ? 1 : 0;
    canMove ^= 1;
    if (canMove != 0) {
        if (*step > 0) {
            if ((g_collisionPushedSides & COLLISION_PUSHED_NEG_X) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        } else {
            if ((g_collisionPushedSides & COLLISION_PUSHED_POS_X) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        }
    }
    return canMove;
}

/* 0x800B704C */
uint32_t IsVerticalMoveUnblocked(ShortVector *step)
{
    uint32_t blocked = 0;
    uint32_t canMove;
    if (g_collisionMove.y == 0 || ABS(g_collisionMove.y) < ABS(step->y)) {
        blocked = 1;
    }
    canMove = blocked ^ 1;
    if (canMove != 0) {
        if (step->y > 0) {
            if ((g_collisionPushedSides & COLLISION_PUSHED_NEG_Y) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        } else {
            if ((g_collisionPushedSides & COLLISION_PUSHED_POS_Y) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        }
    }
    return canMove;
}

/* 0x800B7354 */
uint32_t IsZStepWithinLimitAndFree(short *step)
{
    uint32_t blocked = 0;
    uint32_t canMove;
    if (g_collisionMove.z == 0 || ABS(g_collisionMove.z) < ABS(((const ShortVector *)step)->z)) {
        blocked = 1;
    }
    canMove = blocked ^ 1;
    if (canMove != 0) {
        if (((const ShortVector *)step)->z > 0) {
            if ((g_collisionPushedSides & COLLISION_PUSHED_NEG_Z) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        } else {
            if ((g_collisionPushedSides & COLLISION_PUSHED_POS_Z) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        }
    }
    return canMove;
}

/* 0x800B7408 */
int IsZMoveFree(ShortVector *step)
{
    int canMove;
    canMove = (g_collisionMove.z == 0 || step->z == 0) ^ 1;
    if (canMove != 0) {
        if (step->z > 0) {
            if ((g_collisionPushedSides & COLLISION_PUSHED_NEG_Z) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        } else {
            if ((g_collisionPushedSides & COLLISION_PUSHED_POS_Z) == 0) {
                canMove &= 1;
            } else {
                canMove = 0;
            }
        }
    }
    return canMove;
}

typedef union FacePushInputPoint {
    CornerPushPoint corner;
    ShortVector vector;
    short halves[4];
} FacePushInputPoint;

/* 0x800B687C */
uint32_t PushOutAlongFace(short *position, uint32_t face)
{
    FacePushInputPoint push;
    switch ((int32_t)face) {
        case 0:
            push.vector.z = (uint16_t)g_collisionWallMax.z - position[2];
            position[2] += push.vector.z;
            SetCollisionSideFlagsZ(&push.vector);
            break;
        case 1:
            push.vector.z = (uint16_t)g_collisionWallMin.z - position[2];
            position[2] += push.vector.z;
            SetCollisionSideFlagsZ(&push.vector);
            break;
        case 2:
            push.vector.x = (uint16_t)g_collisionWallMax.x - position[0];
            position[0] += push.vector.x;
            SetCollisionSideFlagsX(push.halves);
            break;
        case 3:
            push.vector.x = (uint16_t)g_collisionWallMin.x - position[0];
            position[0] += push.vector.x;
            SetCollisionSideFlagsX(push.halves);
            break;
        default:
            return 0;
    }
    return 0;
}

/* 0x800B6958 */
int PushOutToCorner(CornerPushPoint *position, int dir)
{
    int dx;
    int dz;
    switch (dir) {
        case 0:
            dx = g_collisionWallMax.x - position->x;
            dz = g_collisionWallMax.z - position->z;
            break;
        case 1:
            dx = g_collisionWallMax.x - position->x;
            dz = g_collisionWallMin.z - position->z;
            break;
        case 2:
            dx = g_collisionWallMin.x - position->x;
            dz = g_collisionWallMin.z - position->z;
            break;
        case 3:
            dx = g_collisionWallMin.x - position->x;
            dz = g_collisionWallMax.z - position->z;
            break;
        default:
            return 0;
    }
    {
        int ax;
        FacePushInputPoint push;
        int az;
        ax = dx < 0 ? -dx : dx;
        az = dz < 0 ? -dz : dz;
        if (ax > az) {
            push.vector.x = az * ((dx > 0) * 2 - 1);
            push.vector.z = dz;
        } else {
            push.vector.x = dx;
            push.vector.z = ((dz > 0) * 2 - 1) * ax;
        }
        position->x += push.vector.x;
        position->z += push.vector.z;
        SetCollisionSideFlagsX(push.halves);
        SetCollisionSideFlagsZ(&push.vector);
    }
    return 0;
}

/* 0x800B574C */
int CollideWithCellShape2(short *box, int shapeType)
{
    int minX;
    int minZ;
    int maxZ;
    int maxX;
    int slopeMinX;
    int slopeMinZ;
    int margin;
    int edgeX;
    int edgeZ;
    minX = box[0] -= g_collisionShape.maxX;
    maxX = box[1] -= g_collisionShape.minX;
    minZ = box[4] -= g_collisionShape.maxZ;
    maxZ = box[5] -= g_collisionShape.minZ;
    if (shapeType < 0x25 || shapeType > 0x26) {
        margin = 13;
        slopeMinX = minX - g_collisionShape.maxX * 2 - 13;
        slopeMinZ = minZ - g_collisionShape.maxZ * 2 - 13;
    } else {
        margin = 0;
        slopeMinX = minX;
        slopeMinZ = minZ;
    }
    edgeX = (int32_t)((uint32_t)maxX -
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.z - slopeMinZ) * (maxX - slopeMinX)) /
                                 (maxZ - slopeMinZ)) -
                      1U);
    if ((int32_t)((uint32_t)edgeX - margin) < slopeMinX) {
        edgeX = slopeMinX;
    }
    if (minX > edgeX) {
        edgeX = minX;
    }
    edgeZ = (int32_t)((uint32_t)maxZ -
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.x - slopeMinX) * (maxZ - slopeMinZ)) /
                                 (maxX - slopeMinX)) -
                      1U);
    if ((int32_t)((uint32_t)edgeZ - margin) < slopeMinZ) {
        edgeZ = slopeMinZ;
    }
    if (minZ > edgeZ) {
        edgeZ = minZ;
    }
    if (g_collisionPoint.x > edgeX && g_collisionPoint.x < maxX && g_collisionPoint.z > edgeZ &&
        g_collisionPoint.z < maxZ) {
        if (g_collisionPrevious.x < maxX && g_collisionPrevious.z < maxZ) {
            g_collisionWallMin.x = edgeX;
            g_collisionWallMax.x = maxX;
            g_collisionWallMin.z = edgeZ;
            g_collisionWallMax.z = maxZ;
            return 1;
        }
        g_collisionWallMin.x = minX;
        g_collisionWallMax.x = maxX;
        g_collisionWallMin.z = minZ;
        g_collisionWallMax.z = maxZ;
        return 2;
    }
    return 0;
}

/* 0x800B59A4 */
int CollideWithCellShape3(short *box, int shapeType)
{
    int minX;
    int maxX;
    int minZ;
    int maxZ;
    int slopeMinX;
    int slopeMaxZ;
    int margin;
    int edgeX;
    int edgeZ;
    minX = (box[0] -= g_collisionShape.maxX);
    maxX = (box[1] -= g_collisionShape.minX);
    minZ = (box[4] -= g_collisionShape.maxZ);
    maxZ = (box[5] -= g_collisionShape.minZ);
    if (shapeType < 0x35 || shapeType > 0x36) {
        slopeMinX = minX - g_collisionShape.maxX * 2 - 13;
        margin = 13;
        slopeMaxZ = maxZ - g_collisionShape.minZ * 2 + 13;
    } else {
        margin = 0;
        slopeMinX = minX;
        slopeMaxZ = maxZ;
    }
    edgeX = (int32_t)((uint32_t)slopeMinX +
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.z - minZ) * (maxX - slopeMinX)) /
                                 (slopeMaxZ - minZ)) -
                      1U);
    if ((int32_t)((uint32_t)edgeX - margin) < slopeMinX) {
        edgeX = slopeMinX;
    }
    if (minX > edgeX) {
        edgeX = minX;
    }
    edgeZ = (int32_t)((uint32_t)minZ +
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.x - slopeMinX) * (slopeMaxZ - minZ)) /
                                 (maxX - slopeMinX)) +
                      1U);
    if ((int32_t)((uint32_t)edgeZ + margin) > slopeMaxZ) {
        edgeZ = slopeMaxZ;
    }
    if (maxZ < edgeZ) {
        edgeZ = maxZ;
    }
    if (g_collisionPoint.x > edgeX && g_collisionPoint.x < maxX && g_collisionPoint.z > minZ &&
        g_collisionPoint.z < edgeZ) {
        if (g_collisionPrevious.x < maxX && g_collisionPrevious.z > minZ) {
            g_collisionWallMin.x = (short)edgeX;
            g_collisionWallMax.x = (short)maxX;
            g_collisionWallMin.z = (short)minZ;
            g_collisionWallMax.z = (short)edgeZ;
            return 1;
        }
        g_collisionWallMin.x = (short)minX;
        g_collisionWallMax.x = (short)maxX;
        g_collisionWallMin.z = (short)minZ;
        g_collisionWallMax.z = (short)maxZ;
        return 2;
    }
    return 0;
}

/* 0x800B5BFC */
int CollideWithCellShape4(int16_t *box, int mode)
{
    int minX;
    int maxX;
    int minZ;
    int maxZ;
    int slopeMaxX;
    int slopeMaxZ;
    int margin;
    int edgeX;
    int edgeZ;
    int pointX;
    minX = box[0] -= g_collisionShape.maxX;
    maxX = box[1] -= g_collisionShape.minX;
    minZ = box[4] -= g_collisionShape.maxZ;
    maxZ = box[5] -= g_collisionShape.minZ;
    if (mode < 0x45 || mode > 0x46) {
        margin = 13;
        slopeMaxX = maxX - g_collisionShape.minX * 2 + 13;
        slopeMaxZ = maxZ - g_collisionShape.minZ * 2 + 13;
    } else {
        margin = 0;
        slopeMaxX = maxX;
        slopeMaxZ = maxZ;
    }
    edgeX = (int32_t)((uint32_t)slopeMaxX -
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.z - minZ) * (slopeMaxX - minX)) /
                                 (slopeMaxZ - minZ)) +
                      1U);
    if ((int32_t)((uint32_t)edgeX + margin) > slopeMaxX)
        edgeX = slopeMaxX;
    if (maxX < edgeX)
        edgeX = maxX;
    pointX = g_collisionPoint.x;
    edgeZ = (int32_t)((uint32_t)slopeMaxZ -
                      (uint32_t)((int32_t)((uint32_t)(pointX - minX) * (slopeMaxZ - minZ)) / (slopeMaxX - minX)) + 1U);
    if ((int32_t)((uint32_t)edgeZ + margin) > slopeMaxZ)
        edgeZ = slopeMaxZ;
    if (maxZ < edgeZ)
        edgeZ = maxZ;
    if (pointX > minX && pointX < edgeX && g_collisionPoint.z > minZ && g_collisionPoint.z < edgeZ) {
        if (g_collisionPrevious.x > minX && g_collisionPrevious.z > minZ) {
            g_collisionWallMin.x = (int16_t)minX;
            g_collisionWallMax.x = (int16_t)edgeX;
            g_collisionWallMin.z = (int16_t)minZ;
            g_collisionWallMax.z = (int16_t)edgeZ;
            return 1;
        }
        g_collisionWallMin.x = (int16_t)minX;
        g_collisionWallMax.x = (int16_t)maxX;
        g_collisionWallMin.z = (int16_t)minZ;
        g_collisionWallMax.z = (int16_t)maxZ;
        return 2;
    }
    return 0;
}

/* 0x800B5E50 */
int CollideWithCellShape5(short *box, int shapeType)
{
    int minX;
    int maxX;
    int minZ;
    int maxZ;
    int slopeMaxX;
    int slopeMinZ;
    int edgeX;
    int edgeZ;
    int pointX;
    int margin;
    minX = box[0] -= g_collisionShape.maxX;
    maxX = box[1] -= g_collisionShape.minX;
    minZ = box[4] -= g_collisionShape.maxZ;
    maxZ = box[5] -= g_collisionShape.minZ;
    if (shapeType < 0x55 || shapeType > 0x56) {
        slopeMinZ = minZ;
        slopeMaxX = maxX - g_collisionShape.minX * 2 + 13;
        margin = 13;
        slopeMinZ = slopeMinZ - g_collisionShape.maxZ * 2 - 13;
    } else {
        margin = 0;
        slopeMaxX = maxX;
        slopeMinZ = minZ;
    }
    edgeX = (int32_t)((uint32_t)minX +
                      (uint32_t)((int32_t)((uint32_t)(g_collisionPoint.z - slopeMinZ) * (slopeMaxX - minX)) /
                                 (maxZ - slopeMinZ)) +
                      1U);
    if ((int32_t)((uint32_t)edgeX + margin) > slopeMaxX) {
        edgeX = slopeMaxX;
    }
    if (maxX < edgeX) {
        edgeX = maxX;
    }
    pointX = g_collisionPoint.x;
    edgeZ = (int32_t)((uint32_t)slopeMinZ +
                      (uint32_t)((int32_t)((uint32_t)(pointX - minX) * (maxZ - slopeMinZ)) / (slopeMaxX - minX)) - 1U);
    if ((int32_t)((uint32_t)edgeZ - margin) < slopeMinZ) {
        edgeZ = slopeMinZ;
    }
    if (minZ > edgeZ) {
        edgeZ = minZ;
    }
    if (pointX > minX && pointX < edgeX && g_collisionPoint.z > edgeZ && g_collisionPoint.z < maxZ) {
        if (g_collisionPrevious.x > minX && g_collisionPrevious.z < maxZ) {
            g_collisionWallMin.x = minX;
            g_collisionWallMax.x = edgeX;
            g_collisionWallMin.z = edgeZ;
            g_collisionWallMax.z = maxZ;
            return 1;
        }
        g_collisionWallMin.x = minX;
        g_collisionWallMax.x = maxX;
        g_collisionWallMin.z = minZ;
        g_collisionWallMax.z = maxZ;
        return 2;
    }
    return 0;
}

void SetCollisionOffset(uint32_t *shift)
{
    uint32_t value;
    if (shift != 0) {
        value = *shift;
        *(uint32_t *)&g_collisionShape.minX = value;
        value = shift[1];
        *(uint32_t *)&g_collisionShape.minY = value;
        value = shift[2];
        *(uint32_t *)&g_collisionShape.minZ = value;
        return;
    }
    *(uint32_t *)&g_collisionShape.minX = 0;
    *(uint32_t *)&g_collisionShape.minY = 0;
    *(uint32_t *)&g_collisionShape.minZ = 0;
}

/* The map cell grid's bounds, one byte each in fast memory. */
typedef struct MapCellBound {
    uint8_t value;
} MapCellBound;

#define g_mapCellMinXBound (*(MapCellBound *)FAST_MEMORY(0x1F800094))
#define g_mapCellMinZBound (*(MapCellBound *)FAST_MEMORY(0x1F800095))
#define g_mapCellCountXBound (*(MapCellBound *)FAST_MEMORY(0x1F800098))
#define g_mapCellCountZBound (*(MapCellBound *)FAST_MEMORY(0x1F800099))

/* 0x800B7554 */
int ListMapCellsAroundPoint(short *point)
{
    int px, pz;
    int cx, cz;
    int i, n, j;
    int duplicate;
    int column;
    int row;
    int cellValue;
    MapCell *cell;

    (*(CollisionCellOffset *)&g_collisionCellOffsets[2]).x = 0x8000;
    (*(CollisionCellOffset *)&g_collisionCellOffsets[0]).x = 0x8000;
    (*(CollisionCellOffset *)&g_collisionCellOffsets[1]).z = 0x8000;
    (*(CollisionCellOffset *)&g_collisionCellOffsets[0]).z = 0x8000;
    px = point[0];
    if ((px & 0x1ff) > 0x100) {
        (*(CollisionCellOffset *)&g_collisionCellOffsets[3]).x = 0x8200;
        (*(CollisionCellOffset *)&g_collisionCellOffsets[1]).x = 0x8200;
    } else {
        (*(CollisionCellOffset *)&g_collisionCellOffsets[3]).x = 0x7E00;
        (*(CollisionCellOffset *)&g_collisionCellOffsets[1]).x = 0x7E00;
    }
    pz = point[2];
    if ((pz & 0x1ff) > 0x100) {
        (*(CollisionCellOffset *)&g_collisionCellOffsets[3]).z = 0x8200;
        (*(CollisionCellOffset *)&g_collisionCellOffsets[2]).z = 0x8200;
    } else {
        (*(CollisionCellOffset *)&g_collisionCellOffsets[3]).z = 0x7E00;
        (*(CollisionCellOffset *)&g_collisionCellOffsets[2]).z = 0x7E00;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        cx = px + (uint16_t)g_collisionCellOffsets[i].x >> 9;
        column = cx - g_mapCellMinXBound.value;
        if ((uint32_t)column < g_mapCellCountXBound.value) {
            cz = pz + (uint16_t)g_collisionCellOffsets[i].z >> 9;
            row = cz - g_mapCellMinZBound.value;
            if ((uint32_t)row < g_mapCellCountZBound.value) {
                cell = g_mapCells + (g_mapCellCountXBound.value * row + column);
                cellValue = *(int16_t *)&cell->attribute;
                if (cellValue <= 0) {
                    duplicate = 0;
                    for (j = 0; j < n; j++) {
                        if (((cellValue | *(int16_t *)g_collisionCellList[j]) & 0x4000) == 0 &&
                            (cellValue & 0x7ff) == (*(uint16_t *)g_collisionCellList[j] & 0x7ff)) {
                            duplicate = 1;
                            break;
                        }
                    }
                    if (duplicate) {
                        continue;
                    }
                    if (cellValue & 0x400) {
                        g_collisionCellPoints[n].word = ((cx << 9) + 0x8000 & 0xffff) | ((cz << 9) - 0x8000) << 16;
                    }
                    g_collisionCellList[n] = cell;
                    n++;
                }
            }
        }
    }
    return n;
}

/* 0x800B9C1C */
void ClearCollisionLinksForOwner(void *owner)
{
    Actor *actor;
    Model *model;
    int32_t liveSlots;
    int i;
    int j;
    ClearCollisionLinkIfOwned(owner, (struct EntityBody *)&g_player);
    actor = g_actors;
    liveSlots = g_actorLiveMask;
    for (i = 0; i < 24; i++, actor++) {
        if ((liveSlots << i) < 0) {
            ClearCollisionLinkIfOwned(owner, (struct EntityBody *)actor);
        }
    }
    model = g_models;
    /* Each word of live models is checked for 64 models (the shift uses only the low five bits of j) and one model
       is skipped between words, so the walk runs past the 64-model pool. */
    for (i = 0; i < 2; i++, model++) {
        liveSlots = g_modelLiveMasks[i];
        for (j = 0; j < 64; j++, model++) {
            if ((liveSlots << (j & 31)) < 0 && model < g_models + 64) {
                ClearCollisionLinkIfOwned(owner, (struct EntityBody *)model);
            }
        }
    }
}

/* 0x800B98DC */
uint32_t FindEntityShapeFloor(EntityBody *mover, EntityBody *solid, EntityPosition *org, int mode, uint32_t mask)
{
    CollisionShape box;
    MATRIX matrix;
    EntityPosition point;
    SVECTOR neg;
    int best;
    int *shapeList;
    MapPiecePlacement *shape;
    int shapeCount;
    uint32_t flags;
    int range;

    g_collisionAgainstEntity = 1;
    g_collisionPushedSides = 0;
    best = 32767;
    if (mode == 0) {
        point = mover->position.coordinates;
        neg.x = -solid->rotation.pitch;
        neg.y = -solid->rotation.heading;
        neg.z = -solid->rotation.roll;
        RotMatrixZXY(&neg, &matrix);
        TransformCollisionVector(&matrix, &point, org);
        g_collisionPoint.x = point.x.parts.units;
        g_collisionPoint.y = point.y.parts.units;
        g_collisionPoint.z = point.z.parts.units;
    } else {
        g_collisionPoint.x = mover->position.components.x.parts.units;
        g_collisionPoint.y = mover->position.components.y.parts.units;
        g_collisionPoint.z = mover->position.components.z.parts.units;
    }
    g_collisionPrevious.x = mover->previousPosition.x.parts.units;
    g_collisionPrevious.y = mover->previousPosition.y.parts.units;
    g_collisionPrevious.z = mover->previousPosition.z.parts.units;
    switch (GetEntityPool(solid->index)) {
        case 0x20:
            shapeList = *(int **)&((Actor *)solid)->modelCollisionShapes;
            break;
        case 0x60:
            shapeList = *(int **)&((Model *)solid)->modelCollisionShapesData.modelCollisionShapes;
            break;
        default:
            return 0;
    }
    shapeCount = *shapeList;
    shape = (MapPiecePlacement *)(shapeList + 1);
    do {
        flags = shape->typeAndGroups;
        if (!((flags >> 16) & mask)) {
            shape++;
            continue;
        }
        flags &= 0xffff;
        range = shape->xRange.packed;
        box.minX = org->x.parts.units + range;
        box.maxX = org->x.parts.units + (range >> 16);
        range = shape->zRange.packed;
        box.minZ = org->z.parts.units + range;
        box.maxZ = org->z.parts.units + (range >> 16);
        if (g_cellShapeCollisionTests[(flags & 0xf0) >> 4](&box, flags) == 0) {
            shape++;
            continue;
        }
        range = shape->yRange.packed;
        box.minY = org->y.parts.units + range;
        box.maxY = org->y.parts.units + (range >> 16);
        TestCollisionShapeType(&box, flags, 0);
        if (best > box.minY && g_collisionPoint.y < box.maxY) {
            best = box.minY + g_collisionShape.maxY;
        }
        shape++;
    } while (--shapeCount != 0);
    if (best == 32767) {
        return 0;
    }
    if (g_collisionPoint.y < best - mover->collisionShape->maxY - 48) {
        return 0;
    }
    if (mode == 0) {
        neg.x = -neg.x;
        neg.y = -neg.y;
        point.y.value = best << 16;
        neg.z = -neg.z;
        RotMatrixYXZ(&neg, &matrix);
        TransformCollisionVector(&matrix, &point, org);
        return point.y.parts.units << 16 | 1;
    }
    return best << 16 | 1;
}

/* 0x80044568 */
int TestMapMoveAhead(Actor *entity, uint32_t heading, short distance)
{
    /* The GTE reads 8 bytes and keeps its intermediate vectors in aligned places on the stack. */
    struct {
        uint32_t matrix[8];
        VECTOR rotated;
        VECTOR target;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.target.x = (uint32_t)entity->position.components.x.value + ((uint32_t)work.rotated.x << 16);
    work.target.y = (uint32_t)entity->position.components.y.value + ((uint32_t)work.rotated.y << 16);
    work.target.z = (uint32_t)entity->position.components.z.value + ((uint32_t)work.rotated.z << 16);
    return TestLineMapCollision((EntityPosition *)&work.target, &entity->position.coordinates, entity->collisionShape,
                                GetEntityCollisionGroup(entity->index));
}

/* 0x80044810 */
int TestMoveAhead(Actor *entity, uint32_t heading, short distance)
{
    struct {
        uint32_t matrix[8];
        VECTOR rotated;
        VECTOR target;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.target.x = (uint32_t)entity->position.components.x.value + ((uint32_t)work.rotated.x << 16);
    work.target.y = (uint32_t)entity->position.components.y.value + ((uint32_t)work.rotated.y << 16);
    work.target.z = (uint32_t)entity->position.components.z.value + ((uint32_t)work.rotated.z << 16);
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    return SweepBoxAgainstMapCells((EntityPosition *)&work.target, &entity->position.coordinates,
                                   (signed char)entity->airborne, GetEntityCollisionGroup(entity->index));
}

/* 0x80044698 */
int TestMapLineAhead(EntityBody *entity, short *from, uint32_t heading, short distance)
{
    struct {
        int matrix[8];
        VECTOR rotated;
        VECTOR end;
        VECTOR start;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.end.x = ((uint32_t)from[0] + (uint32_t)work.rotated.x) << 16;
    work.end.y = ((uint32_t)from[1] + (uint32_t)work.rotated.y) << 16;
    work.end.z = ((uint32_t)from[2] + (uint32_t)work.rotated.z) << 16;
    work.start.x = (uint32_t)from[0] << 16;
    work.start.y = (uint32_t)from[1] << 16;
    work.start.z = (uint32_t)from[2] << 16;
    return TestLineMapCollision((EntityPosition *)&work.end, (EntityPosition *)&work.start, entity->collisionShape,
                                GetEntityCollisionGroup(entity->index));
}

/* 0x8004494C */
uint32_t SweepMapLineAhead(EntityBody *entity, short *from, uint32_t heading, short distance)
{
    struct {
        int matrix[8];
        VECTOR rotated;
        VECTOR end;
        VECTOR start;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.end.x = ((uint32_t)from[0] + (uint32_t)work.rotated.x) << 16;
    work.end.y = ((uint32_t)from[1] + (uint32_t)work.rotated.y) << 16;
    work.end.z = ((uint32_t)from[2] + (uint32_t)work.rotated.z) << 16;
    work.start.x = (uint32_t)from[0] << 16;
    work.start.y = (uint32_t)from[1] << 16;
    work.start.z = (uint32_t)from[2] << 16;
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    return SweepBoxAgainstMapCells((EntityPosition *)&work.end, (EntityPosition *)&work.start,
                                   (signed char)entity->airborne, GetEntityCollisionGroup(entity->index));
}

/* 0x800FADB0 */
int MoveAndRecordMapHits(Model *entity)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(entity);
    int flags;
    data->flagData.bytes.flags = 0;
    flags = TestEntityMapCollision((EntityBody *)entity);
    if (flags & COLLISION_OFF_MAP)
        data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_OFF_MAP;
    if (flags < 0) {
        flags = MoveEntityWithMapCollision((EntityBody *)entity);
        if (flags < 0)
            entity->position.coordinates = entity->previousPosition;
        if (flags & COLLISION_WALL)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_WALL;
        if (flags & COLLISION_FLOOR)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_FLOOR;
        if (flags & COLLISION_CEILING)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_CEILING;
    }
    return 0;
}

/* 0x800DC094 */
uint16_t g_gaugeFrameCluts[4] = {
    0x7FD0,
    0x7FD2,
    0x7FD3,
    0,
};

/* 0x800BBD10 */
void ShowTopLifeGauge(EntityBody *owner, char type, uint8_t shift, uint32_t color)
{
    Gauge *gauge;
    int i;
    int remaining;
    int frameStyle;
    int count;
    count = 0;
    if (g_gameMode == 2)
        return;
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->owner == owner)
            return;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->kind == 3)
            count++;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    for (i = 0; i < 3; gauge++, i++) {
        if (GAUGE_DATA(gauge)->signedFlags.flags == 0) {
            gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
            gauge->stackIndex = count;
            gauge->kind = 3;
            gauge->frameStyle = type + 3;
            gauge->colorData.bytes.red = (uint8_t)color & 0xfe;
            gauge->colorData.bytes.green = (uint8_t)(color >> 8) & 0xfe;
            gauge->colorData.bytes.blue = (uint8_t)(color >> 16) & 0xfe;
            gauge->colorData.bytes.lifeShift = shift;
            gauge->drainDelay = 0;
            gauge->maxLength = (short)owner->maxLife >> shift;
            gauge->drainLength = owner->life >> shift;
            gauge->owner = owner;
            gauge->x = gauge->maxLength + 336;
            frameStyle = g_topGaugeFrameStyle;
            gauge->clut = g_gaugeFrameCluts[frameStyle];
            gauge->lastLife = owner->life;
            return;
        }
    }
}

/* 0x8003BC68 */
void DrawLockOnReticle(void)
{
    Player *player = &g_player;
    VECTOR viewPoint;
    ModelPartMatrixCopy *matrix;
    EntityPosition playerPoint;
    SVECTOR points[3];
    SVECTOR sxy;
    int flag;
    int lockOnTimer;
    int shift;
    int endAngle;
    if (player->lockOnIndex != 0 && g_eventSceneFlags == 0) {
        lockOnTimer = player->lockOnSoundTimer;
        if (lockOnTimer <= 0) {
            points[0].x = player->lockOnAimPoint.x << g_mapScaleShift;
            points[0].y = player->lockOnAimPoint.y << g_mapScaleShift;
            points[0].z = player->lockOnAimPoint.z << g_mapScaleShift;
        } else {
            points[0].x =
                (player->lockOnAimPoint.x + lockOnTimer * (g_cameraState.position.x - player->lockOnAimPoint.x) / 8)
                << g_mapScaleShift;
            points[0].y =
                (player->lockOnAimPoint.y + lockOnTimer * (g_cameraState.position.y - player->lockOnAimPoint.y) / 8)
                << g_mapScaleShift;
            points[0].z =
                (player->lockOnAimPoint.z + lockOnTimer * (g_cameraState.position.z - player->lockOnAimPoint.z) / 8)
                << g_mapScaleShift;
        }
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&points[0]);
        gte_rt();
        gte_stlvnl(&viewPoint);
        if (viewPoint.z <= g_pointDrawDistance * 4 && viewPoint.z >= 48) {
            gte_rtps_b();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stsxy(&sxy);
                if (IN_WIDE_RANGE(sxy.x, 352, 1024) && (uint16_t)(sxy.y + 136) <= 1024) { /* widescreen */
                    uint32_t colorMask;
                    uint32_t mode;
                    uint32_t color;
                    int outerRadius;
                    int innerRadius;
                    int angle;
                    uint32_t tag;
                    uint32_t *start;
                    EffectPacket *effectPacket;
                    uint32_t *packet;
                    uint32_t *ot;
                    ReticlePiece *piece;
                    int i;
                    int startAngle;
                    uint32_t outerColor;
                    shift = g_mapScaleShift + 16;
                    playerPoint.x.value = player->lockOnAimPoint.x << shift;
                    playerPoint.y.value = player->lockOnAimPoint.y << shift;
                    playerPoint.z.value = player->lockOnAimPoint.z << shift;
                    /* Out of buster range, the mask keeps only the red part of the color. */
                    colorMask = GetDistance3D(&player->position.coordinates, &playerPoint) >
                                        GetWeaponRange(player, ITEM_MEGA_BUSTER) * 128 + 64
                                    ? 0xff
                                    : 0xffff;
                    piece = g_specialWeaponReticlePieces;
                    tag = (g_frameCounter & 0x1f) << 17;
                    start = g_nextPacket;
                    packet = start;
                    effectPacket = (EffectPacket *)g_nextEffectPacket;
                    if (player->specialWeaponMode) {
                        for (i = 0; i < 8; i++, piece++) {
                            color = piece->color;
                            outerColor = piece->outerColor;
                            if (lockOnTimer > 0) {
                                color >>= 2;
                                outerColor >>= 2;
                            }
                            effectPacket->c = color | 0xf0000000;
                            memcpy(&effectPacket->xy, &points[0], sizeof(effectPacket->xy));
                            effectPacket->mode = outerColor | 0x22000000;
                            FIEffectColorsJumped(effectPacket, 1); /* frame interpolation */
                            effectPacket->z = (uint16_t)points[0].z | 0x1000000;
                            effectPacket->tex = piece->innerSize | piece->size << 16;
                            effectPacket->tag = (piece->startAngle | piece->endAngle << 8) | tag;
                            effectPacket++;
                        }
                        g_nextEffectPacket = (uint32_t *)effectPacket;
                        innerRadius = 112;
                        outerRadius = 144;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = colorMask & 0xa0a0;
                        } else {
                            mode = 0xe1000220;
                            color = colorMask & 0xe0e0;
                        }
                    } else {
                        innerRadius = 96;
                        outerRadius = 128;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = 0xa0a000;
                        } else {
                            mode = 0xe1000220;
                            color = 0xe0e000;
                        }
                    }
                    FILockOnArrows(&points[0], innerRadius, outerRadius, mode, color, start); /* frame interpolation */
                    matrix = (ModelPartMatrixCopy *)&g_modelViewMatrix;
                    matrix->copy.v[0] = 4096;
                    matrix->copy.v[1] = 0;
                    matrix->copy.v[2] = 4096;
                    matrix->copy.v[3] = 0;
                    matrix->copy.v[4] = 4096;
                    matrix->copy.v[5] = 0;
                    matrix->copy.v[6] = 0;
                    matrix->copy.v[7] = 0;
                    gte_SetRotMatrix(&matrix->matrix);
                    gte_SetTransMatrix(&matrix->matrix);
                    for (i = 0; i < 4; i++) {
                        ((DR_TPAGE *)packet)->code[0] = mode;
                        ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + 2, 1);
                        packet += 2;
                        angle = i << 10;
                        startAngle = angle - 112;
                        endAngle = angle + 112;
                        shift = 12 - g_mapScaleShift;
                        points[0].x = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[1].x = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[1].y = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].x = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[2].y = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].z = viewPoint.z;
                        points[1].z = viewPoint.z;
                        points[0].z = viewPoint.z;
                        gte_ldv3c(points);
                        gte_rtpt();
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = color | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = color;
                        gte_stsxy3_g4(packet);
                        points[0].x = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        gte_ldv0(&points[0]);
                        gte_rtps();
                        packet[0] = PACKET_TAG(packet + 9, 8);
                        gte_stsxy(&packet[8]);
                        packet += 9;
                    }
                    g_nextPacket = packet;
                    ot = &g_orderingTable[1];
                    packet[-9] = *ot | 0x8000000;
                    *ot = PACKET_ADDRESS(start);
                }
            }
        }
    }
}
