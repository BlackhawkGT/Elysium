#include "game_functions.h"
#include "game_records.h"
#include "map_cell_grid.h"
#include "world_functions.h"

/* 0x800F8B74 */
void MarkOpenMapCell(int x, int z)
{
    short *cell = (short *)GetMapCellAtXZ(x, z);
    if (cell && (*cell & 0xc000) == 0xc000 && !(*cell & 0x1f))
        SetMapCellAttributes((x + 0x8000) >> 9, (z + 0x8000) >> 9, 9, -1);
}
