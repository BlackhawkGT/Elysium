#include "angles.h"
#include "collision_cell_tests.h"
#include "collision_functions.h"
#include "collision_shape.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_cell_list.h"
#include "map_collision_sweep.h"
#include "map_collision_work.h"
#include "map_height.h"
#include "map_piece.h"
#include "map_sweep_runtime.h"
#include "math_macros.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800B1338 */
int FindFloorHeightAt(EntityPosition *position, void *mapShift, int fallDistance, uint32_t collisionGroups)
{
    CollisionShape box;
    short offset[4];
    int count;
    int best;
    int previous;
    int cellCount;
    uint32_t i;
    MapCell *cell;
    uint16_t cellValue;
    MapPiecePlacement *shape;
    uint32_t flags;
    int range;
    int limit;

    WriteOriginalStackBeforeFloorSearch(fallDistance); /* original stack */
    best = 32767;
    g_collisionAgainstEntity = 0;
    g_collisionPushedSides = 0;
    g_collisionPoint.x = position->x.parts.units;
    g_collisionPoint.y = position->y.parts.units;
    g_collisionPoint.z = position->z.parts.units;
    cellCount = ListMapCellsAroundPoint(&g_collisionPoint.x);
    SetCollisionOffset(mapShift);
    do {
        previous = best;
        i = cellCount;
        while (i-- > 0) {
            cell = COLLISION_CELL(i);
            cellValue = cell->attribute;
            if ((cellValue & 0x4800) != 0x800) {
                if ((cellValue & 0x400) && (collisionGroups & 3)) {
                    box.minX = g_collisionCellPoints[i].corner.x & 0xfe00;
                    box.minZ = g_collisionCellPoints[i].corner.z & 0xfe00;
                    box.maxX = box.minX + 512;
                    box.maxZ = box.minZ + 512;
                    if (RunCellBoxTest(0, &box, 0) != 0) { /* original stack */
                        return -0x4000;
                    }
                } else if (cell == GetMapCellAtPoint(&g_collisionPoint.x)) {
                    int cellHeight = GetMapCellHeightAt(cell);
                    if (best > cellHeight) {
                        best = cellHeight;
                    }
                }
                if ((uint16_t)cell->attribute & 0x4000) {
                    continue;
                }
            }
            shape = (MapPiecePlacement *)GetMapPieceWorldPosition(cell->attribute, &count, offset);
            ORIGINAL_STACK_FOR(WRITER_PLAYER_FLOOR, 0x1F800378, ORIGINAL_STACK_HALVES(offset[1], offset[0])); /* original stack */
            do {
                flags = shape->typeAndGroups;
                if ((flags & 0xffff) >= 0x100 || !((flags >> 16) & collisionGroups)) {
                    shape++;
                    continue;
                }
                flags &= 0xffff;
                range = shape->xRange.packed;
                box.minX = offset[0] + range;
                box.maxX = offset[0] + (range >> 16);
                range = shape->zRange.packed;
                box.minZ = offset[2] + range;
                box.maxZ = offset[2] + (range >> 16);
                if (RunCellBoxTest((flags & 0xf0) >> 4, &box, flags) == 0) { /* original stack */
                    shape++;
                    continue;
                }
                range = shape->yRange.packed;
                box.minY = offset[1] + range;
                box.maxY = offset[1] + (range >> 16);
                TestCollisionShapeType(&box, flags, 0);
                if (fallDistance >= 0) {
                    if (best > box.minY) {
                        limit = best;
                        if (g_collisionPoint.y < best) {
                            limit = g_collisionPoint.y;
                        }
                        if (limit < box.maxY) {
                            best = box.minY + g_collisionShape.maxY;
                        }
                    }
                } else if (best > box.minY && g_collisionPoint.y < box.maxY) {
                    best = box.minY + g_collisionShape.maxY;
                }
                shape++;
            } while (--count != 0);
        }
    } while (best != previous);
    return best;
}

/* 0x800B17E0 */
int TestLineMapCollision(EntityPosition *start, EntityPosition *end, void *mapShift, uint32_t collisionGroups)
{
    CollisionShape box;
    short offset[4];
    int count;
    uint32_t i;
    MapCell *cell;
    uint16_t cellValue;
    MapPiecePlacement *shape;
    uint32_t groups;
    int range;
    int coord;
    uint32_t hitFlags;
    uint32_t flags;
    uint32_t originalS0 = 0x800FA344; /* original stack */

    g_collisionAgainstEntity = 0;
    g_collisionPushedSides = 0;
    g_collisionPoint.x = start->x.parts.units;
    g_collisionPoint.y = start->y.parts.units;
    g_collisionPoint.z = start->z.parts.units;
    /* The line test keeps its far end where the box sweep keeps the previous position. */
    g_collisionPrevious.x = end->x.parts.units;
    g_collisionPrevious.y = end->y.parts.units;
    g_collisionPrevious.z = end->z.parts.units;
    if ((g_collisionPoint.x ^ g_collisionPrevious.x) & 0x8000) {
        coord = g_collisionPoint.x;
        if (ABS(coord) > 0x4000) {
            return 0x40000000;
        }
    }
    if ((g_collisionPoint.z ^ g_collisionPrevious.z) & 0x8000) {
        coord = g_collisionPoint.z;
        if (ABS(coord) > 0x4000) {
            return 0x40000000;
        }
    }
    if (GetMapCellAt(start) == 0) {
        return 0x20000000;
    }
    i = ListMapCellsAroundPoint(&g_collisionPoint.x);
    ORIGINAL_STACK_PAIR_FOR(WRITER_STRAIGHT_BULLET, 0x1F800348, 0x800FA344, ORIGINAL_OBJECT_TABLE_ADDRESS); /* original stack */
    SetCollisionOffset(mapShift);
    while (i-- > 0) {
        cell = COLLISION_CELL(i);
        cellValue = cell->attribute;
        if ((cellValue & 0x4800) != 0x800) {
            if ((cellValue & 0x400) && (collisionGroups & 3)) {
                box.minX = g_collisionCellPoints[i].corner.x & 0xfe00;
                box.minZ = g_collisionCellPoints[i].corner.z & 0xfe00;
                box.maxX = box.minX + 512;
                box.maxZ = box.minZ + 512;
                if (RunCellBoxTestOnLine(0, &box, 0, originalS0) != 0) { /* original stack */
                    return (uint16_t)cell->attribute | 0x80000000;
                }
            } else if (cell == GetMapCellAtPoint(&g_collisionPoint.x)) {
                originalS0 = (uint32_t)(int)g_collisionPoint.y; /* original stack */
                if (g_collisionPoint.y > GetMapCellHeightAt(cell) - g_collisionShape.maxY) {
                    g_collisionHitShapeType = 0xff;
                    return (uint16_t)cell->attribute | 0x80000000;
                }
            }
            if ((uint16_t)cell->attribute & 0x4000) {
                continue;
            }
        }
        shape = (MapPiecePlacement *)GetMapPieceWorldPosition(cell->attribute, &count, offset);
        do {
            flags = shape->typeAndGroups;
            originalS0 = flags & 0xffff; /* original stack */
            if ((flags & 0xffff) >= 0x100 || !((flags >> 16) & collisionGroups)) {
                shape++;
                continue;
            }
            groups = flags >> 16;
            flags &= 0xffff;
            range = shape->xRange.packed;
            box.minX = offset[0] + range;
            box.maxX = offset[0] + (range >> 16);
            range = shape->zRange.packed;
            box.minZ = offset[2] + range;
            box.maxZ = offset[2] + (range >> 16);
            if (RunCellBoxTestOnLine((flags & 0xf0) >> 4, &box, flags, originalS0) == 0) { /* original stack */
                shape++;
                continue;
            }
            range = shape->yRange.packed;
            box.minY = offset[1] + range;
            box.maxY = offset[1] + (range >> 16);
            ORIGINAL_STACK_FOR(WRITER_STRAIGHT_BULLET, 0x1F800350, originalS0); /* original stack */
            TestCollisionShapeType(&box, flags, 0);
            if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY) {
                g_collisionHitShapeType = flags;
                hitFlags = ((groups & 0x10) << 12) | 0x80000000;
                return (uint16_t)cell->attribute | hitFlags;
            }
            shape++;
        } while (--count != 0);
    }
    return 0;
}

/* 0x800B3614 */
uint32_t SweepBoxAgainstMapCells(EntityPosition *position, EntityPosition *previousPosition, int airborne,
                                 uint32_t collisionGroups)
{
    SweepCollisionOffset off;
    CollisionShape box;
    int count;
    int cellCount;
    int iter;
    uint32_t i;
    int code;
    uint32_t res;
    int shapeHit;
    int floorY;
    MapPiecePlacement *shape;
    int value;
    int dx;
    int dy;
    int dz;

    ORIGINAL_STACK_FOR(WRITER_LEOPORDO_MOVE, 0x1F800300, (ORIGINAL_STACK(0x1F800300) & 0xffff) | 0x80070000); /* original stack */
    res = 0;
    iter = 0;
    g_collisionAgainstEntity = 0;
    g_collisionPushedSides = 0;
    g_collisionPoint.x = position->x.parts.units;
    g_collisionPoint.y = position->y.parts.units;
    g_collisionPoint.z = position->z.parts.units;
    g_collisionPrevious.x = previousPosition->x.parts.units;
    g_collisionPrevious.y = previousPosition->y.parts.units;
    g_collisionPrevious.z = previousPosition->z.parts.units;
    g_collisionAirborne = airborne;
    g_collisionPushBackXY = 0;
    g_collisionPushBackZ = 0;
    g_collisionAppliedPushXY = 0;
    g_collisionAppliedPushZ = 0;
    cellCount = ListMapCellsAroundPoint(&g_collisionPoint.x);
retry:
    i = cellCount;
    while (i-- > 0) {
        g_collisionMove.x = g_collisionPoint.x - g_collisionPrevious.x;
        g_collisionMove.y = g_collisionPoint.y - g_collisionPrevious.y;
        g_collisionMove.z = g_collisionPoint.z - g_collisionPrevious.z;
        /* One pointer walks the cell and then the cell's collision boxes. */
        shape = (MapPiecePlacement *)COLLISION_CELL(i);
        code = *(short *)shape;
        if ((code & 0x4800) != 0x800) {
            if ((code & 0x400) && (collisionGroups & 3)) {
                box.minX = g_collisionCellPoints[i].corner.x & 0xfe00;
                box.minZ = g_collisionCellPoints[i].corner.z & 0xfe00;
                box.maxX = box.minX + 512;
                box.maxZ = box.minZ + 512;
                shapeHit = g_cellShapeCollisionTests[0](&box, 0);
                ORIGINAL_STACK_FOR(WRITER_STRAIGHT_BULLET, 0x1F800350, ORIGINAL_STACK_HALVES(box.maxX, box.minX)); /* original stack */
                if (shapeHit != 0) {
                    box.minY = -0x4000;
                    box.maxY = 0x4000;
                    res = CollideBoxWithCellShape(&box, 2, shapeHit);
                    if (res != 0) {
                        goto apply;
                    }
                }
            } else if ((MapCell *)shape == GetMapCellAtPoint(&g_collisionPoint.x)) {
                if (g_collisionPoint.y > (floorY = GetMapCellHeightAt(shape) - g_collisionShape.maxY)) {
                    res = 1;
                    g_collisionAppliedPushXY = 0;
                    g_collisionAppliedPushZ = 0;
                    g_collisionPoint.y = floorY;
                    if (g_collisionMove.y > 0) {
                        g_collisionAirborne = 0;
                    }
                    break;
                }
            }
            if (code & 0x4000) {
                res = 0;
                continue;
            }
        }
        shape = (MapPiecePlacement *)GetMapPieceWorldPosition(code, &count, (short *)&off);
        WriteOriginalStackAfterSweepOffset(off.x, off.y); /* original stack */
        do {
            res = shape->typeAndGroups;
            if ((res & 0xffff) >= 0x100 || !((res >> 16) & collisionGroups)) {
                res = 0;
                shape++;
            } else {
                res &= 0xffff;
                value = shape->xRange.packed;
                box.minX = off.x + value;
                box.maxX = off.x + (value >> 16);
                value = shape->zRange.packed;
                box.minZ = off.z + value;
                box.maxZ = off.z + (value >> 16);
                shapeHit = g_cellShapeCollisionTests[(res & 0xf0) >> 4](&box, res);
                ORIGINAL_STACK_FOR(WRITER_STRAIGHT_BULLET, 0x1F800350, ORIGINAL_STACK_HALVES(box.maxX, box.minX)); /* original stack */
                if (shapeHit == 0) {
                    res = 0;
                    shape++;
                } else {
                    value = shape->yRange.packed;
                    box.minY = off.y + value;
                    box.maxY = off.y + (value >> 16);
                    res = CollideBoxWithCellShape(&box, res, shapeHit);
                    if (res != 0) {
                        goto apply;
                    }
                    shape++;
                }
            }
        } while (--count != 0);
    }
    if (res != 0) {
    apply:
        g_collisionPoint.x += g_collisionAppliedPushX;
        g_collisionPoint.y += g_collisionAppliedPushY;
        g_collisionPoint.z += g_collisionAppliedPushZ;
        g_collisionAppliedPushXY = g_collisionPushBackXY;
        g_collisionAppliedPushZ = g_collisionPushBackZ;
        g_collisionPushBackXY = 0;
        g_collisionPushBackZ = 0;
        if (iter++ < 8) {
            goto retry;
        }
        value = 0x80001000;
    } else {
        dx = position->x.parts.units - g_collisionPoint.x;
        dy = position->y.parts.units - g_collisionPoint.y;
        dz = position->z.parts.units - g_collisionPoint.z;
        /* The hit sides go into the same variable as the box halves above. */
        value = 0;
        if ((dx | dy | dz) != 0) {
            if (ABS(dx) > ABS(dz)) {
                if (ABS(dx) > ABS(dy)) {
                    if (dx > 0) {
                        value = 1;
                    } else {
                        value = 2;
                    }
                } else if (dy > 0) {
                    value = 5;
                } else {
                    value = 6;
                }
            } else if (ABS(dz) > ABS(dy)) {
                if (dz > 0) {
                    value = 3;
                } else {
                    value = 4;
                }
            } else if (dy > 0) {
                value = 5;
            } else {
                value = 6;
            }
            if (dx != 0) {
                if (dx > 0) {
                    value |= 0x100;
                } else {
                    value |= 0x200;
                }
            }
            if (dy != 0) {
                if (dy > 0) {
                    value |= 0x1000;
                } else {
                    value |= 0x2000;
                }
            }
            if (dz != 0) {
                if (dz > 0) {
                    value |= 0x400;
                } else {
                    value |= 0x800;
                }
            }
        }
    }
    return value;
}

/* 0x800B3BB8 */
/* Pushes the collision point out of one of a cell's collision shapes (box, wall face, corner or slope). */
int CollideBoxWithCellShape(CollisionShape *box, uint16_t type, int shapeHit)
{
    int x0, x1, y, y1, z0, z1;
    int y0;
    int ya, yb;
    int slopeY, ret, pushOptions;
    int dx, dz, d, push;

    y = box->minY;
    y1 = box->maxY;
    x0 = box->minX;
    x1 = box->maxX;
    z0 = box->minZ;
    z1 = box->maxZ;
    ya = y - g_collisionShape.maxY;
    yb = y1 - g_collisionShape.minY;
    y0 = y;
    slopeY = 0;
    ret = 0;
    switch (type &= 0xff) {
        case 0:
            pushOptions = 0x43;
            break;
        case 1:
            pushOptions = 0;
            break;
        case 2:
        case 0x1C:
            pushOptions = 1;
            break;
        case 3:
            pushOptions = 0xc1;
            break;
        case 0x1B:
            if (g_collisionPrevious.x > x0 && g_collisionPrevious.x < x1 && g_collisionPrevious.z > z0 &&
                g_collisionPrevious.z < z1) {
                pushOptions = 0x41;
            } else {
                pushOptions = 0x43;
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            if (g_collisionPoint.y > ya && g_collisionPoint.y < yb) {
                ret = 1;
                PushOutAlongFace((short *)&g_collisionPoint, type - 8);
            }
            return ret;
        case 12:
        case 13:
        case 14:
        case 15:
            if (g_collisionPoint.y > ya && g_collisionPoint.y < yb) {
                ret = 1;
                PushOutToCorner((CornerPushPoint *)&g_collisionPoint, type - 0xc);
            }
            return ret;
        case 4:
        case 0x10:
        case 0x25:
        case 0x56:
            y -= (y1 - y) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            slopeY = y + (y1 - y) * (g_collisionPoint.z - z0) / (z1 - z0);
            if (slopeY < y0) {
                slopeY = y0;
            }
            push = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                if (type != 4) {
                    g_collisionWallMax.z -= push;
                } else {
                    g_collisionWallMin.z += push;
                }
            }
            pushOptions = 0x20;
            if (type != 4)
                goto slopeMinY;
            goto slopeMaxY;
        case 5:
        case 0x11:
        case 0x36:
        case 0x45:
            dz = z1 - z0;
            y -= (y1 - y) * (g_collisionShape.maxZ - g_collisionShape.minZ) / dz;
            slopeY = y + (y1 - y) * (z1 - g_collisionPoint.z) / dz;
            if (slopeY < y0) {
                slopeY = y0;
            }
            push = dz * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                if (type != 5) {
                    g_collisionWallMin.z += push;
                } else {
                    g_collisionWallMax.z -= push;
                }
            }
            pushOptions = 0x20;
            if (type != 5)
                goto slopeMinY;
            goto slopeMaxY;
        case 6:
        case 0x12:
        case 0x26:
        case 0x35:
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            slopeY = y + (y1 - y) * (g_collisionPoint.x - x0) / (x1 - x0);
            if (slopeY < y0) {
                slopeY = y0;
            }
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                if (type != 6) {
                    g_collisionWallMax.x -= push;
                } else {
                    g_collisionWallMin.x += push;
                }
            }
            pushOptions = 0x10;
            if (type != 6)
                goto slopeMinY;
            goto slopeMaxY;
        case 7:
        case 0x13:
        case 0x46:
        case 0x55:
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            slopeY = y + (y1 - y) * (x1 - g_collisionPoint.x) / (x1 - x0);
            if (slopeY < y0) {
                slopeY = y0;
            }
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                if (type != 7) {
                    g_collisionWallMin.x += push;
                } else {
                    g_collisionWallMax.x -= push;
                }
            }
            pushOptions = 0x10;
            if (type != 7)
                goto slopeMinY;
            goto slopeMaxY;
        case 0x18:
            dz = z1 - z0;
            y += y - y1 - (y1 - y) * (g_collisionShape.maxZ - g_collisionShape.minZ) / dz;
            if (g_collisionPoint.z < z0 + dz / 2) {
                slopeY = y + (y1 - y) * (z1 - g_collisionPoint.z) / dz;
                if (slopeY < y0) {
                    slopeY = y0;
                }
                d = dz * (y1 - g_collisionPoint.y) / (y1 - y);
                if (d > 0) {
                    g_collisionWallMin.z += d;
                }
            } else {
                slopeY = y + (y1 - y) * (g_collisionPoint.z - z0) / dz;
                if (slopeY < y0) {
                    slopeY = y0;
                }
                d = dz * (y1 - g_collisionPoint.y) / (y1 - y);
                if (d > 0) {
                    g_collisionWallMax.z -= d;
                }
            }
            pushOptions = 0x20;
            goto slopeMinY;
        case 0x19:
            y += y - y1 - (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            if (g_collisionPoint.x > x0 + (x1 - x0) / 2) {
                slopeY = y + (y1 - y) * (g_collisionPoint.x - x0) / (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
                d = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
                if (d > 0) {
                    g_collisionWallMax.x -= d;
                }
            } else {
                slopeY = y + (y1 - y) * (x1 - g_collisionPoint.x) / (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
                d = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
                if (d > 0) {
                    g_collisionWallMin.x += d;
                }
            }
            pushOptions = 0x10;
            goto slopeMinY;
        case 0x1A:
            y += y - y1;
            d = 0;
            if (g_collisionPoint.x < x0 + (g_collisionPoint.z - z0) * (x1 - x0) / (z1 - z0)) {
                d = 2;
            }
            if (g_collisionPoint.x < x0 + (z1 - g_collisionPoint.z) * (x1 - x0) / (z1 - z0)) {
                d |= 1;
            }
            switch (d) {
                case 0:
                    slopeY = y + (y1 - y) * (g_collisionPoint.x - x0) / (x1 - x0);
                    d = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
                    if (d > 0) {
                        g_collisionWallMax.x -= d;
                    }
                    break;
                case 1:
                    slopeY = y + (y1 - y) * (z1 - g_collisionPoint.z) / (z1 - z0);
                    d = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
                    if (d > 0) {
                        g_collisionWallMin.z += d;
                    }
                    break;
                case 2:
                    slopeY = y + (y1 - y) * (g_collisionPoint.z - z0) / (z1 - z0);
                    d = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
                    if (d > 0) {
                        g_collisionWallMax.z -= d;
                    }
                    break;
                case 3:
                    slopeY = y + (y1 - y) * (x1 - g_collisionPoint.x) / (x1 - x0);
                    d = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
                    if (d > 0) {
                        g_collisionWallMin.x += d;
                    }
                    break;
            }
            pushOptions = 0;
            goto slopeMinY;
        case 0x20:
        case 0x30:
        case 0x40:
        case 0x50:
            pushOptions = 0x43;
            goto cornerShape;
        case 0x21:
        case 0x31:
        case 0x41:
        case 0x51:
            pushOptions = 0;
            goto cornerShape;
        case 0x22:
        case 0x32:
        case 0x42:
        case 0x52:
            pushOptions = 1;
            goto cornerShape;
        case 0x27:
        case 0x37:
        case 0x47:
        case 0x57:
            if (g_collisionPrevious.x > x0 && g_collisionPrevious.x < x1 && g_collisionPrevious.z > z0 &&
                g_collisionPrevious.z < z1) {
                pushOptions = 0x41;
            } else {
                pushOptions = 0x43;
            }
            goto cornerShape;
        case 0x23:
        case 0x24:
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMin.x += push;
            }
            push = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMin.z += push;
            }
        case 0x16:
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            if (type == 0x23) {
                slopeY = y1 - (y1 - y) * ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z)) / (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
            } else {
                slopeY = y + (y1 - y) *
                                 ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) /
                                 (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
            }
            pushOptions = 0x30;
            goto slopeMinY;
        case 0x33:
        case 0x34:
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMin.x += push;
            }
            push = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMax.z -= push;
            }
        case 0x17:
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            if (type == 0x33) {
                slopeY = y1 - (y1 - y) * ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0)) / (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
            } else {
                slopeY = y + (y1 - y) *
                                 ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0) + g_collisionShape.minX) /
                                 (x1 - x0);
                if (slopeY < y0) {
                    slopeY = y0;
                }
            }
            pushOptions = 0x30;
            goto slopeMinY;
        case 0x43:
        case 0x44:
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMax.x -= push;
            }
            push = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMax.z -= push;
            }
        case 0x14:
            dx = x1 - x0;
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / dx;
            if (type == 0x43) {
                slopeY = y1 - (y1 - y) * ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0)) / dx;
                if (slopeY < y0) {
                    slopeY = y0;
                }
            } else {
                slopeY =
                    y + (y1 - y) * ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0) + g_collisionShape.minX) / dx;
                if (slopeY < y0) {
                    slopeY = y0;
                }
            }
            pushOptions = 0x30;
            goto slopeMinY;
        case 0x53:
        case 0x54:
            push = (x1 - x0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMax.x -= push;
            }
            push = (z1 - z0) * (y1 - g_collisionPoint.y) / (y1 - y);
            if (push > 0) {
                g_collisionWallMin.z += push;
            }
        case 0x15:
            dx = x1 - x0;
            y -= (y1 - y) * (g_collisionShape.maxX - g_collisionShape.minX) / dx;
            if (type == 0x53) {
                slopeY = y1 - (y1 - y) * ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z)) / dx;
                if (slopeY < y0) {
                    slopeY = y0;
                }
            } else {
                slopeY =
                    y + (y1 - y) * ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) / dx;
                if (slopeY < y0) {
                    slopeY = y0;
                }
            }
            pushOptions = 0x30;
            goto slopeMinY;
        default:
            return ret;
    }
    if (g_collisionPoint.y > ya && g_collisionPoint.y < yb) {
        ret = 1;
        g_collisionWallMin.y = ya;
        g_collisionWallMax.y = yb;
        if (PushOutAgainstMoveDirection(&g_collisionPoint.x, &g_collisionPrevious.x, pushOptions) != 0) {
            if (g_collisionAirborne != 0 && g_collisionMove.y >= 0) {
                *(short *)&g_collisionAirborne = 0x100;
            }
            g_collisionAppliedPushXY = 0;
            g_collisionAppliedPushZ = 0;
        }
    }
    return ret;
cornerShape:
    if (g_collisionPoint.y > ya && g_collisionPoint.y < yb) {
        ret = 1;
        g_collisionWallMin.y = ya;
        g_collisionWallMax.y = yb;
        if (shapeHit == 1) {
            if (PushOutAtCornerWithHeight(&g_collisionPoint, (type & 0xf0) << 4 | pushOptions) != 0) {
                if (g_collisionAirborne != 0 && g_collisionMove.y >= 0) {
                    *(short *)&g_collisionAirborne = 0x100;
                }
                g_collisionAppliedPushXY = 0;
                g_collisionAppliedPushZ = 0;
            }
        } else {
            if (PushOutAgainstMoveDirection(&g_collisionPoint.x, &g_collisionPrevious.x, pushOptions) != 0) {
                if (g_collisionAirborne != 0 && g_collisionMove.y >= 0) {
                    *(short *)&g_collisionAirborne = 0x100;
                }
                g_collisionAppliedPushXY = 0;
                g_collisionAppliedPushZ = 0;
            }
        }
    }
    return ret;
slopeMinY:
    slopeY -= g_collisionShape.maxY;
    if (g_collisionPoint.y > slopeY && g_collisionPoint.y < yb) {
        ret = 1;
        g_collisionWallMin.y = slopeY;
        g_collisionWallMax.y = yb;
        if (PushOutAgainstMoveDirection(&g_collisionPoint.x, &g_collisionPrevious.x, pushOptions | 0x43) != 0) {
            if (g_collisionAirborne != 0 && g_collisionMove.y >= 0) {
                *(short *)&g_collisionAirborne = 0x100;
            }
            g_collisionAppliedPushXY = 0;
            g_collisionAppliedPushZ = 0;
        }
    }
    return ret;
slopeMaxY:
    slopeY -= g_collisionShape.minY;
    if (g_collisionPoint.y > ya && g_collisionPoint.y < slopeY) {
        ret = 1;
        g_collisionWallMin.y = ya;
        g_collisionWallMax.y = slopeY;
        if (PushOutAgainstMoveDirection(&g_collisionPoint.x, &g_collisionPrevious.x, pushOptions | 0xc1) != 0) {
            g_collisionAppliedPushXY = 0;
        }
        g_collisionAppliedPushZ = 0;
    }
    return ret;
}

/* 0x800B17A0 */
int TestEntityMapCollision(EntityBody *entity)
{
    uint32_t entityCollisionMask;
    entityCollisionMask = GetEntityCollisionGroup(entity->index);
    return TestLineMapCollision(&entity->position.coordinates, &entity->previousPosition, entity->collisionShape,
                                entityCollisionMask);
}

/* 0x800B280C */
int MeasureWallAhead(Player *entity)
{
    uint32_t entityCollisionMask;
    uint32_t entityPool;
    int turnAngle;
    entityCollisionMask = GetEntityCollisionGroup(entity->index);
    entityPool = GetEntityPool(entity->index);
    if (entityPool != 0) {
        turnAngle = 0;
    } else {
        turnAngle = entity->rotationOffset.heading;
    }
    /* The X distance is in the low half, the Z distance in the high half. */
    return (int)GetDistanceToNearestWall((uint32_t *)&entity->position, (short *)entity->collisionShape,
                                         entity->rotation.heading - turnAngle, entityCollisionMask);
}

/* 0x800B2870 */
uint32_t GetDistanceToNearestWall(int *position, short *bounds, int heading, uint32_t collisionGroups)
{
    CollisionShape box;
    SweepCollisionOffset pieceOrigin;
    int count;
    uint32_t cellCount;
    int bestX;
    int bestZ;
    int wallAngle;
    int facing;
    uint32_t flags;
    uint32_t type;
    int range;
    MapPiecePlacement *shape;
    int inside;
    int px;
    int pz;
    int distanceX;
    int distanceZ;
    bestZ = 32767;
    bestX = 32767;
    g_collisionAgainstEntity = 0;
    g_collisionPushedSides = 0;
    g_collisionPoint.x = ((short *)position)[1];
    g_collisionPoint.y = ((short *)position)[3];
    g_collisionPoint.z = ((short *)position)[5];
    cellCount = ListMapCellsAroundPoint(&g_collisionPoint.x);
    SetCollisionOffset((uint32_t *)bounds);
    while (cellCount-- > 0) {
        if (*(uint16_t *)COLLISION_CELL(cellCount) & 0x4000) {
            continue;
        }
        shape = (MapPiecePlacement *)GetMapPieceWorldPosition(*(uint16_t *)COLLISION_CELL(cellCount), &count,
                                                              (short *)&pieceOrigin);
        do {
            flags = shape->typeAndGroups;
            if ((flags & 0xffff) >= 0x100 || !((flags >> 16) & collisionGroups)) {
                shape++;
                continue;
            }
            range = shape->xRange.packed;
            box.minX = pieceOrigin.x + range;
            box.maxX = pieceOrigin.x + (range >> 16);
            range = shape->zRange.packed;
            box.minZ = pieceOrigin.z + range;
            box.maxZ = pieceOrigin.z + (range >> 16);
            type = (flags & 0xf0) >> 4;
            if (type < 2) {
                facing = (heading + ANGLE_45) >> 10 & 3;
                if ((facing & 1) == 0) {
                    inside = g_collisionPoint.x > box.minX;
                    if (inside) {
                        inside = g_collisionPoint.x < box.maxX;
                    }
                } else {
                    inside = g_collisionPoint.z > box.minZ;
                    if (inside) {
                        inside = g_collisionPoint.z < box.maxZ;
                    }
                }
                if (inside) {
                    g_cellShapeCollisionTests[type](&box, flags);
                    range = shape->yRange.packed;
                    box.minY = pieceOrigin.y + range;
                    box.maxY = pieceOrigin.y + (range >> 16);
                    TestCollisionShapeType(&box, flags, 1);
                    if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY) {
                        switch (facing) {
                            case 0:
                                pz = box.maxZ - g_collisionPoint.z;
                                if (ABS(bestZ) > ABS(pz) && g_collisionPoint.z > box.minZ) {
                                    bestZ = pz;
                                    g_collisionWallHeading = 0;
                                }
                                break;
                            case 1:
                                px = box.maxX - g_collisionPoint.x;
                                if (ABS(bestX) > ABS(px) && g_collisionPoint.x > box.minX) {
                                    bestX = px;
                                    g_collisionWallHeading = ANGLE_90;
                                }
                                break;
                            case 2:
                                pz = box.minZ - g_collisionPoint.z;
                                if (ABS(bestZ) > ABS(pz) && g_collisionPoint.z < box.maxZ) {
                                    bestZ = pz;
                                    g_collisionWallHeading = ANGLE_180;
                                }
                                break;
                            case 3:
                                px = box.minX - g_collisionPoint.x;
                                if (ABS(bestX) > ABS(px) && g_collisionPoint.x < box.maxX) {
                                    bestX = px;
                                    g_collisionWallHeading = ANGLE_270;
                                }
                                break;
                        }
                    }
                }
            } else if (g_collisionPoint.x > box.minX && g_collisionPoint.x < box.maxX &&
                       g_collisionPoint.z > box.minZ && g_collisionPoint.z < box.maxZ) {
                if (type & 1) {
                    wallAngle = ratan2(box.maxX - box.minX, box.maxZ - box.minZ);
                } else {
                    wallAngle = ratan2(box.minX - box.maxX, box.maxZ - box.minZ) + ANGLE_90;
                }
                if (type == ((heading - wallAngle + ANGLE_225) >> 10 & 3) + 2) {
                    g_cellShapeCollisionTests[type](&box, flags);
                    range = shape->yRange.packed;
                    box.minY = pieceOrigin.y + range;
                    box.maxY = pieceOrigin.y + (range >> 16);
                    TestCollisionShapeType(&box, flags, 1);
                    if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY) {
                        if (type & 1) {
                            px = box.minX +
                                 (box.maxX - box.minX) * (g_collisionPoint.z - box.minZ) / (box.maxZ - box.minZ);
                            pz = box.minZ +
                                 (box.maxZ - box.minZ) * (g_collisionPoint.x - box.minX) / (box.maxX - box.minX);
                        } else {
                            px = box.minX +
                                 (box.maxX - box.minX) * (g_collisionPoint.z - box.maxZ) / (box.minZ - box.maxZ);
                            pz = box.minZ +
                                 (box.maxZ - box.minZ) * (g_collisionPoint.x - box.maxX) / (box.minX - box.maxX);
                        }
                        distanceX = (px - g_collisionPoint.x) * ABSDIFF(pz, g_collisionPoint.z) /
                                    (ABSDIFF(px, g_collisionPoint.x) + ABSDIFF(pz, g_collisionPoint.z));
                        distanceZ = (pz - g_collisionPoint.z) * ABSDIFF(px, g_collisionPoint.x) /
                                    (ABSDIFF(px, g_collisionPoint.x) + ABSDIFF(pz, g_collisionPoint.z));
                        if (distanceX > 0) {
                            distanceX -= bounds[1];
                            if (distanceX < 0) {
                                distanceX = 0;
                            }
                        } else {
                            distanceX -= bounds[0];
                            if (distanceX > 0) {
                                distanceX = 0;
                            }
                        }
                        if (distanceZ > 0) {
                            distanceZ -= bounds[5];
                            if (distanceZ < 0) {
                                distanceZ = 0;
                            }
                        } else {
                            distanceZ -= bounds[4];
                            if (distanceZ > 0) {
                                distanceZ = 0;
                            }
                        }
                        if (ABS(bestX) > ABS(distanceX)) {
                            bestX = distanceX;
                            g_collisionWallHeading = (wallAngle + type * ANGLE_90) & ANGLE_MASK;
                        }
                        if (ABS(bestZ) > ABS(distanceZ)) {
                            bestZ = distanceZ;
                            g_collisionWallHeading = (wallAngle + type * ANGLE_90) & ANGLE_MASK;
                        }
                    }
                }
            }
            shape++;
        } while (--count != 0);
    }
    return (bestX & 0xffff) | (bestZ << 16);
}

/* 0x800B1B84 */
void TestCollisionShapeType(CollisionShape *box, uint16_t type, int mode)
{
    int x0, x1, y0, y1, z0, z1;
    int surfaceY, fromMinZ, fromMaxZ, depth, side, pointX, width, ymin;

    x0 = box->minX;
    y0 = box->minY;
    x1 = box->maxX;
    /* The slope cases lower y0; ymin keeps the starting bottom, which their results never go below. */
    ymin = y0;
    surfaceY = 0;
    z0 = box->minZ;
    z1 = box->maxZ;
    y1 = box->maxY;
    switch (type &= 0xff) {
        case 1:
        case 0x21:
        case 0x31:
        case 0x41:
        case 0x51:
            if (mode != 0) {
                box->minY = y1;
            }
            break;
        case 4:
        case 0x10:
        case 0x25:
        case 0x56:
            y0 -= (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            surfaceY = y0 + (y1 - y0) * (g_collisionPoint.z - z0) / (z1 - z0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 5:
        case 0x11:
        case 0x36:
        case 0x45:
            y0 -= (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            surfaceY = y0 + (y1 - y0) * (z1 - g_collisionPoint.z) / (z1 - z0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 6:
        case 0x12:
        case 0x26:
        case 0x35:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            surfaceY = y0 + (y1 - y0) * (g_collisionPoint.x - x0) / (x1 - x0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 7:
        case 0x13:
        case 0x46:
        case 0x55:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            surfaceY = y0 + (y1 - y0) * (x1 - g_collisionPoint.x) / (x1 - x0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 0x18:
            surfaceY = y0 + (y0 - y1) - (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            if (g_collisionPoint.z > z0 + (z1 - z0) / 2) {
                box->minY = surfaceY + (y1 - surfaceY) * (g_collisionPoint.z - z0) / (z1 - z0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            } else {
                box->minY = surfaceY + (y1 - surfaceY) * (z1 - g_collisionPoint.z) / (z1 - z0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            }
            break;
        case 0x19:
            surfaceY = y0 + (y0 - y1) - (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            pointX = g_collisionPoint.x;
            if (pointX > x0 + (x1 - x0) / 2) {
                box->minY = surfaceY + (y1 - surfaceY) * (pointX - x0) / (x1 - x0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            } else {
                box->minY = surfaceY + (y1 - surfaceY) * (x1 - pointX) / (x1 - x0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            }
            break;
        case 0x1a:
            fromMinZ = g_collisionPoint.z - z0;
            surfaceY = y0 + (y0 - y1);
            width = x1 - x0;
            depth = z1 - z0;
            pointX = g_collisionPoint.x;
            side = 0;
            if (pointX < x0 + fromMinZ * width / depth) {
                side = 2;
            }
            fromMaxZ = z1 - g_collisionPoint.z;
            if (pointX < x0 + fromMaxZ * width / depth) {
                side |= 1;
            }
            switch (side) {
                case 0:
                    box->minY = surfaceY + (y1 - surfaceY) * (pointX - x0) / width;
                    break;
                case 1:
                    box->minY = surfaceY + (y1 - surfaceY) * fromMaxZ / depth;
                    break;
                case 2:
                    box->minY = surfaceY + (y1 - surfaceY) * fromMinZ / depth;
                    break;
                case 3:
                    box->minY = surfaceY + (y1 - surfaceY) * (x1 - pointX) / width;
                    break;
            }
            break;
        case 0x23:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x16:
        case 0x24:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x33:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x17:
        case 0x34:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x43:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x14:
        case 0x44:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x53:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x15:
        case 0x54:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
    }
    if (type >= 4 && type <= 7) {
        box->maxY = surfaceY;
    }
    if (type >= 0x10 && type <= 0x13) {
        box->minY = surfaceY;
    }
    if (type >= 0x20 && (type & 7) >= 5 && (type & 7) <= 6) {
        box->minY = surfaceY;
    }
    box->minY -= g_collisionShape.maxY;
    box->maxY -= g_collisionShape.minY;
}
