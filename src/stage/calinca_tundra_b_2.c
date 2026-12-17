#include "map_piece.h"
#include "gameplay_state.h"
#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "stage_event_state.h"

/* 0x800E7324 */
void PrepareCalincaTundraB_Area(void)
{
    unsigned cellIndex;
    unsigned area = g_gameplayState.location.bytes.area;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (area == 2)
        SetAreaAutoNav(255, 0, 0);
    else
        SetAreaAutoNav(0, g_calincaTundraBAutoNavTargets, g_calincaTundraBAutoNavExits);
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress >= 16) {
        cellIndex = g_mapCellCountX * (69 - g_mapCellMinZ) + 41;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}
