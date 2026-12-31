#include "collision_cell_tests.h"
#include "collision_state.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_cell_grid.h"
#include "map_collision_work.h"
#include "map_height.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "scalar_types.h"

/* 0x800B12F0 */
long GetEntityFloorHeight(EntityBody *entity)
{
    uint32_t entityCollisionMask;
    entityCollisionMask = GetEntityCollisionGroup(entity->index);
    return FindFloorHeightAt(&entity->position.coordinates, entity->collisionShape,
                             entity->position.components.y.parts.units - entity->previousPosition.y.parts.units,
                             entityCollisionMask);
}

/* 0x800B1660 */
int GetMapCellHeightAt(void *p)
{
    int fx;
    int fz;
    int packedHeights;
    short otherDiagonal;
    int height1;
    int height2;
    int height3;
    fx = g_collisionPoint.x & 0x1ff;
    fz = 0x1ff - (g_collisionPoint.z & 0x1ff);
    packedHeights = ((MapCell *)p)->corners;
    height1 = ((MapCellData *)p)->cornerHeights.heights[1] << 4;
    height2 = ((MapCellData *)p)->cornerHeights.heights[2] << 4;
    height3 = ((uint32_t)packedHeights >> 24) << 4;
    otherDiagonal = *(uint16_t *)p & MAP_ATTR_DIAGONAL;
    packedHeights = (packedHeights & 0xff) << 4;
    if (otherDiagonal == 0) {
        if (fz <= 0x1ff - fx) {
            return (packedHeights - height1) * fx / 512 + (packedHeights - height2) * fz / 512 - packedHeights;
        }
        return (height2 - height3) * fx / 512 + (height1 - height3) * fz / 512 - height1 - height2 + height3;
    }
    if (fz <= fx) {
        return (packedHeights - height1) * fx / 512 + (height1 - height3) * fz / 512 - packedHeights;
    }
    return (height2 - height3) * fx / 512 + (packedHeights - height2) * fz / 512 - packedHeights;
}

/* 0x800B1164 */
MapCell *GetMapCellAt(EntityPosition *position)
{
    uint32_t z;
    uint32_t x;
    uint32_t columnCount;
    x = (position->x.parts.units + 0x8000 >> 9) - g_mapCellMinX;
    columnCount = g_mapCellCountX;
    if (x >= columnCount || (z = (position->z.parts.units + 0x8000 >> 9) - g_mapCellMinZ) >= g_mapCellCountZ) {
        return 0;
    }
    return g_mapCells + (columnCount * z + x);
}

/* 0x800B11EC */
MapCell *GetMapCellAtPoint(short *point)
{
    uint32_t z;
    uint32_t x;
    uint32_t columnCount;
    x = (point[0] + 0x8000 >> 9) - g_mapCellMinX;
    columnCount = g_mapCellCountX;
    if (x >= columnCount || (z = (point[2] + 0x8000 >> 9) - g_mapCellMinZ) >= g_mapCellCountZ) {
        return 0;
    }
    return g_mapCells + (columnCount * z + x);
}

/* 0x800BB028 */
void LoadVisitedMapCells(int useTemplate)
{
    if (useTemplate == 0) {
        ZeroWordRange(g_collisionWorkspace, g_visitedMapCellsEnd);
    } else {
        Copy32ByteUnits(g_savedVisitedMapCells, g_collisionWorkspace, 48);
    }
}
