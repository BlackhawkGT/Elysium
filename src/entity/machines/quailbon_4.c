#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "quailbon_path.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "quailbon_target_cells.h"

/* 0x800EF2D8 */
int Quailbon_SearchGridPath(int cellX, int cellZ, int depth, int cameFrom)
{
    int occupants;
    int nextDepth;
    int found;
    int direction;
    direction = 0;
    if (depth != 0) {
        nextDepth = IsGridCellBlocked(cellX, cellZ);
        if (nextDepth != 0) {
            return 0;
        }
        nextDepth = depth - 1;
        if (cameFrom != 3 && (found = Quailbon_SearchGridPath(cellX, cellZ - 1, nextDepth, 1), found != 0)) {
            return 1;
        }
        if (cameFrom != 4 && (found = Quailbon_SearchGridPath(cellX - 1, cellZ, nextDepth, 2), found != 0)) {
            return 2;
        }
        if (cameFrom != 1 && (found = Quailbon_SearchGridPath(cellX, cellZ + 1, nextDepth, 3), found != 0)) {
            return 3;
        }
        if (cameFrom != 2 && (nextDepth = Quailbon_SearchGridPath(cellX + 1, cellZ, nextDepth, 4), nextDepth != 0)) {
            return 4;
        }
    } else {
        if (cellX < 0 || cellX > 6 || cellZ < 0 || cellZ > 6) {
            return 0;
        }
        if (cellX == g_quailbonTargetCellX && cellZ == g_quailbonTargetCellZ) {
            direction = cameFrom;
            occupants = g_quailbonGrid[cellX + cellZ * 7];
            if ((occupants & 3) != 0) {
                direction = -direction;
            } else if (occupants != 0) {
                direction = 0;
            }
        }
    }
    return direction;
}
