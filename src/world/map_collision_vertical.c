#include "entity.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "map_collision_work.h"
#include "math_macros.h"

#define COLLISION_PUSHED_POS_Y 0x10u
#define COLLISION_PUSHED_NEG_Y 0x20u
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0x800B6458 */
int PushOutAtCornerWithHeight(ShortVector *position, int corner)
{
    ShortVector push;
    ShortVector pushSize;
    int dx;
    int dz;
    int canMoveVertically;

    /* Bits 8 and up hold the shape class (2 to 5), which says which corner of the wall box to push around. */
    switch ((corner >> 8) - 2) {
        case 0:
            dx = g_collisionWallMin.x - 1 - position->x;
            dz = g_collisionWallMin.z - 1 - position->z;
            break;
        case 1:
            dx = g_collisionWallMin.x - 1 - position->x;
            dz = g_collisionWallMax.z + 1 - position->z;
            break;
        case 2:
            dx = g_collisionWallMax.x + 1 - position->x;
            dz = g_collisionWallMax.z + 1 - position->z;
            break;
        case 3:
            dx = g_collisionWallMax.x + 1 - position->x;
            dz = g_collisionWallMin.z - 1 - position->z;
            break;
        default:
            return 0;
    }
    push.x = dx * dz * dz / (dx * dx + dz * dz);
    push.z = dx * dz * dx / (dx * dx + dz * dz);
    if (push.x != 0) {
        if (push.x > 0) {
            push.x++;
            if (push.x > dx) {
                push.x = dx;
            }
        } else {
            push.x--;
            if (push.x < dx) {
                push.x = dx;
            }
        }
    }
    if (push.z != 0) {
        if (push.z > 0) {
            push.z++;
            if (push.z > dz) {
                push.z = dz;
            }
        } else {
            push.z--;
            if (push.z < dz) {
                push.z = dz;
            }
        }
    }
    if (g_collisionMove.y >= 0 || (corner & 2) != 0) {
        push.y = g_collisionWallMin.y - g_collisionPoint.y;
    } else {
        push.y = g_collisionWallMax.y - g_collisionPoint.y;
    }
    pushSize.x = ABS(push.x);
    pushSize.z = ABS(push.z);
    pushSize.y = ABS(push.y);
    if (g_collisionAirborne == 0) {
        pushSize.y -= 32;
        if (pushSize.y < 0) {
            pushSize.y = 0;
        }
    }
    if ((corner & 0x40) != 0) {
        canMoveVertically = IsVerticalMoveUnblockedWithMargin(&push);
    } else {
        canMoveVertically = IsVerticalMoveUnblocked(&push) & corner;
    }
    if ((g_collisionMove.x | g_collisionMove.z) != 0 || pushSize.y > 64) {
        if (canMoveVertically == 0 || pushSize.x < pushSize.y || pushSize.z < pushSize.y) {
            position->x += push.x;
            position->z += push.z;
            g_collisionAppliedPushX = 0;
            g_collisionAppliedPushZ = 0;
            g_collisionPushedSides = 0;
            return 0;
        }
    }
    position->y += push.y;
    g_collisionPushBack.y = -push.y;
    SetCollisionSideFlagsY(&push);
    return 1;
}

/* 0x800B7100 */
uint32_t IsYMoveFree(const ShortVector *step)
{
    uint32_t canMove;
    canMove = (g_collisionMove.y == 0 || step->y == 0) ? 1 : 0;
    canMove ^= 1;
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

/* 0x800B7188 */
uint32_t IsVerticalMoveUnblockedWithMargin(ShortVector *step)
{
    uint32_t canMove;
    canMove =
        (ABS(g_collisionMove.y) + MAX(48, MAX(ABS(g_collisionMove.x), ABS(g_collisionMove.z)) + 16) < ABS(step->y)) ^ 1;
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
