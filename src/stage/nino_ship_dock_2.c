#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E76DC */
void PrepareNinoShipDockArea(void)
{
    unsigned cellIndex;
    unsigned progress;
    SetAreaAutoNav(4, g_ninoShipDockAutoNavAreas, g_ninoShipDockAutoNavExits);
    progress = g_gameplayState.storyProgress;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (progress >= 7 && g_gameplayState.location.bytes.area == 0) {
        cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 60;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 2);
    }
}
