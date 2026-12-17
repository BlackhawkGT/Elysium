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

/* 0x800E7310 */
void PrepareNinoRuinsD_Area(void)
{
    unsigned cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_gameplayState.location.bytes.area == 5) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED) != 0) {
            cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 65;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED) == 0) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x92)); /* PS1 wrap */
    }
}
