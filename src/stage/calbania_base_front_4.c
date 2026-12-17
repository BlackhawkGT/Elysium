#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "stage_event_state.h"
#include "flag_names.h"

/* 0x800E789C */
void PrepareCalbaniaBaseFrontArea(void)
{
    int flagSet;
    int i;
    uint16_t *cell;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_storyProgress < 17) {
        SetAreaAutoNav(5, g_calbaniaBaseFrontAutoNavAreas, g_calbaniaBaseFrontAutoNavExits);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 0);
    } else {
        SetAreaAutoNav(5, g_calbaniaBaseFrontLateAutoNavAreas, g_calbaniaBaseFrontLateAutoNavExits);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 0);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
    }
    if (g_storyProgress < 9 || (g_storyProgress == 9 && !IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_11_SEEN))) {
        flagSet = IsGameFlagSet(FLAG_GLYDES_BASE_A_ENEMIES_DEFEATED);
        if (flagSet != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (70 - g_mapCellMinX)].attribute, 1);
        }
    } else {
        i = 0;
        cell = g_calbaniaBaseFrontStory9Cells;
        do {
            SetMapPieceState(
                g_mapCells[g_mapCellCountX * ((*cell & 0xff) - g_mapCellMinZ) + ((*cell >> 8) - g_mapCellMinX)]
                    .attribute,
                1);
            cell++;
            i++;
        } while (i < 14);
    }
}
