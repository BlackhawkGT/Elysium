#include "ps1_libgte.h"

#include "libgte.h"
#include "struct_copies.h"
#include "entity_pair_collision.h"
#include "map_sweep_runtime.h"
#include "math_macros.h"
#include "game_functions.h"
#include "world_functions.h"


/* 0x800B931C */
uint32_t PushOutOfEntityShapes(EntityBody *solid, EntityPosition *org, EntityPosition *pos, EntityPosition *dst,
                               int mode, uint32_t mask)
{
    int pass;
    MATRIX matrix;
    SVECTOR neg;
    CollisionShape box;
    MapPiecePlacement *shape;
    int *shapeData;
    int shapeCount;
    /* Also holds the result. */
    int range;
    int hit;
    int shapeHit;
    uint32_t flags;
    int dx;
    int dy;
    int dz;

    g_collisionAgainstEntity = 1;
    g_collisionPushedSides = 0;
    hit = 0;
    pass = 0;
    if (mode == 0) {
        neg.x = -solid->rotation.pitch;
        neg.y = -solid->rotation.heading;
        neg.z = -solid->rotation.roll;
        RotMatrixZXY(&neg, &matrix);
        TransformCollisionVector(&matrix, dst, org);
        TransformCollisionVector(&matrix, pos, org);
    }
    g_collisionPoint.x = pos->x.parts.units;
    g_collisionPoint.y = pos->y.parts.units;
    g_collisionPoint.z = pos->z.parts.units;
    g_collisionPrevious.x = dst->x.parts.units;
    g_collisionPrevious.y = dst->y.parts.units;
    g_collisionPrevious.z = dst->z.parts.units;
    g_collisionPushBackX = 0;
    g_collisionPushBackY = 0;
    g_collisionPushBackZ = 0;
    g_collisionAppliedPushX = 0;
    g_collisionAppliedPushY = 0;
    g_collisionAppliedPushZ = 0;
    switch (GetEntityPool(solid->index)) {
        case 0x20:
            shapeData = *(int **)&((Actor *)solid)->modelCollisionShapes;
            break;
        case 0x60:
            shapeData = *(int **)&((Model *)solid)->modelCollisionShapesData.modelCollisionShapes;
            break;
        default:
            return 0;
    }
nextPass:
    shapeCount = *shapeData;
    shape = (MapPiecePlacement *)(shapeData + 1);
    g_collisionMove.x = g_collisionPoint.x - g_collisionPrevious.x;
    g_collisionMove.y = g_collisionPoint.y - g_collisionPrevious.y;
    g_collisionMove.z = g_collisionPoint.z - g_collisionPrevious.z;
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
        shapeHit = g_cellShapeCollisionTests[(flags & 0xf0) >> 4](&box, flags);
        if (shapeHit == 0) {
            hit = 0;
            shape++;
            continue;
        }
        range = shape->yRange.packed;
        box.minY = org->y.parts.units + range;
        box.maxY = org->y.parts.units + (range >> 16);
        hit = CollideBoxWithCellShape(&box, flags, shapeHit);
        if (hit != 0) {
            break;
        }
        shape++;
    } while (--shapeCount != 0);
    if (hit != 0) {
        g_collisionPoint.x += g_collisionAppliedPushX;
        g_collisionPoint.y += g_collisionAppliedPushY;
        g_collisionPoint.z += g_collisionAppliedPushZ;
        g_collisionAppliedPushXY = g_collisionPushBackXY;
        g_collisionAppliedPushZ = g_collisionPushBackZ;
        g_collisionPushBackX = 0;
        g_collisionPushBackY = 0;
        g_collisionPushBackZ = 0;
        if (pass++ < 8) {
            goto nextPass;
        }
        range = 0x80000000;
    } else {
        dx = pos->x.parts.units - g_collisionPoint.x;
        dy = pos->y.parts.units - g_collisionPoint.y;
        dz = pos->z.parts.units - g_collisionPoint.z;
        if ((dx | dy | dz) != 0) {
            if (dx != 0) {
                pos->x.value = (g_collisionPoint.x - (dx > 0) * 2 + 1) << 16;
            }
            if (dz != 0) {
                pos->z.value = (g_collisionPoint.z - (dz > 0) * 2 + 1) << 16;
            }
            if (dy != 0) {
                pos->y.value = (g_collisionPoint.y - (dy > 0) * 2 + 1) << 16;
            }
            if (mode == 0) {
                neg.x = -neg.x;
                neg.y = -neg.y;
                neg.z = -neg.z;
                RotMatrixYXZ(&neg, &matrix);
                TransformCollisionVector(&matrix, pos, org);
            }
            dx = pos->x.parts.units - g_collisionPoint.x;
            dz = pos->z.parts.units - g_collisionPoint.z;
            if (ABS(dx) > ABS(dz)) {
                if (ABS(dx) > ABS(dy)) {
                    range = 2;
                    if (dx > 0) {
                        range = 1;
                    }
                } else {
                    range = 6;
                    if (dy > 0) {
                        range = 5;
                    }
                }
            } else {
                if (ABS(dz) > ABS(dy)) {
                    range = 4;
                    if (dz > 0) {
                        range = 3;
                    }
                } else {
                    range = 6;
                    if (dy > 0) {
                        range = 5;
                    }
                }
            }
            if (dx != 0) {
                if (dx > 0) {
                    range |= 0x400;
                } else {
                    range |= 0x800;
                }
            }
            if (dz != 0) {
                if (dz > 0) {
                    range |= 0x100;
                } else {
                    range |= 0x200;
                }
            }
            if (dy != 0) {
                if (dy > 0) {
                    range |= 0x1000;
                } else {
                    range |= 0x2000;
                }
            }
        } else {
            range = 0;
        }
    }
    return range;
}
