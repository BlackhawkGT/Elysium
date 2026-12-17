#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "elysium_stage.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_piece.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

/* 0x800E75D0 */
void PrepareElysiumArea(void)
{
    int flagSet;
    uint32_t i;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
        i++;
    } while (i < 8);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_GROUP_STAGE);
        i++;
    } while (i < 11);
    switch (g_currentArea) {
        case 0:
            flagSet = IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED);
            if (flagSet == 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            break;
        case 1:
            flagSet = IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED);
            if (flagSet == 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 1);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            } else {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 0);
            }
            break;
        case 2:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            break;
        case 3:
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA3);
            break;
        case 4:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA4);
            break;
        case 5:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA5);
            break;
        case 6:
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA6);
            break;
        case 7:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA7);
            break;
        case 8:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA8);
            break;
        case 9:
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA9);
            break;
        case 10:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA10);
            break;
        case 11:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 3);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA11);
            break;
        case 12:
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA12);
            break;
        case 13:
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(6));
            SetGameFlag(FLAG_DOOR_LOCKED(7));
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetGameFlag(FLAG_ELYSIUM_IN_AREA13);
        default:
            break;
    }
}
