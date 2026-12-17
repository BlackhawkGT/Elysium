#include "scalar_types.h"
#include "game_globals.h"
#include "map_piece.h"

int AreMapCellsSpawnable(int minX, int maxX, int minZ, int maxZ);

/* 0x800DB5F4 */
int IsSpawnSpotFree(int x, int z)
{
    int cellX, cellZ, quadrant;
    x = (uint32_t)x + 0x8000;
    z = (uint32_t)z + 0x8000;
    cellX = (x >> 9) & 0xff;
    cellZ = (z >> 9) & 0xff;
    quadrant = ((x >> 7) & 2) | ((z >> 8) & 1);
    switch (quadrant) {
        case 0:
            return AreMapCellsSpawnable(cellX - 1, cellX, cellZ - 1, cellZ);
        case 1:
            return AreMapCellsSpawnable(cellX - 1, cellX, cellZ, cellZ + 1);
        case 2:
            return AreMapCellsSpawnable(cellX, cellX + 1, cellZ - 1, cellZ);
        case 3:
            return AreMapCellsSpawnable(cellX, cellX + 1, cellZ, cellZ + 1);
        default:
            return -1;
    }
}

/* 0x800DB6BC */
int AreMapCellsSpawnable(int minX, int maxX, int minZ, int maxZ)
{
    short z;
    short x;
    short flags;

    for (z = minZ; z <= maxZ; z++) {
        for (x = minX; x <= maxX; x++) {
            flags = g_mapCells[g_mapCellCountX * (z - g_mapCellMinZ) + (x - g_mapCellMinX)].attribute;
            if (flags >= 0) {
                return -1;
            }
            if (!(flags & 0x4000)) {
                return -1;
            }
            if (flags & 0x400) {
                return -1;
            }
        }
    }
    return 0;
}
