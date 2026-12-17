#include "gameplay_state.h"
#include "map_piece.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_event_state.h"

/* 0x800E72EC */
void PrepareNinoRuinsB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    switch (g_gameplayState.location.bytes.area) {
        case 4:
            if (IsGameFlagSet(FLAG_NINO_RUINS_B_AREA4_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[59 - g_mapCellMinX + g_mapCellCountX * (60 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 10:
            if (IsGameFlagSet(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[63 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute, 1);
            }
            break;
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED) != 0 && g_gameplayState.location.bytes.area != 0xd) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x90)); /* PS1 wrap */
    }
}
