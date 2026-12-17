#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "player.h"
#include "scalar_types.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "stage_event_state.h"

/* 0x800E76D0 */
void PrepareMandaRuinsB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    switch (g_currentArea) {
        case 2:
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA2_BLOCK_DESTROYED))
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            break;
        case 6:
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_B_AREA6_BLOCK_DESTROYED))
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 2);
            break;
    }
}
