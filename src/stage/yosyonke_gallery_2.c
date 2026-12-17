#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "map_piece.h"
#include "yosyonke_gallery.h"
#include "stage_event_state.h"

/* 0x800E7514 */
void PrepareYosyonkeGalleryArea(void)
{
    unsigned int cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_yosyonkeGalleryAutoNavAreas, g_yosyonkeGalleryAutoNavExits);
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress >= 16) {
        cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 63;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}
