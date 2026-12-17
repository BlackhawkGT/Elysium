#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "map_piece.h"
#include "nino_ruins_stage.h"
#include "stage_event_state.h"

/* 0x800E7340 */
void PrepareNinoRuinsC_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    switch (g_gameplayState.location.bytes.area) {
        case 2:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA2_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 5:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (68 - g_mapCellMinZ)].attribute, 1);
            }
            break;
        case 9:
            if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA9_BLOCK_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[66 - g_mapCellMinX + g_mapCellCountX * (64 - g_mapCellMinZ)].attribute, 1);
            }
            break;
    }
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED) == 0 && g_gameplayState.location.bytes.area != 0xf) {
        /* No position is passed, so PlaySoundAt reads whatever is left in that register. */
        PlaySoundAt(0x1e4, GameFlagBytesAsPosition(0x91)); /* PS1 wrap */
    }
}
