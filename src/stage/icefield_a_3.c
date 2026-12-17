#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E74C8 */
void PrepareIcefieldA_Area(void)
{
    if (g_storyProgress < 2)
        SetAreaAutoNav(1, g_icefieldAEarlyAutoNavAreas, g_icefieldAEarlyAutoNavExits);
    else
        SetAreaAutoNav(1, g_icefieldALateAutoNavAreas, g_icefieldALateAutoNavExits);

    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    switch (g_gameplayState.storyProgress) {
        case 0:
            return;
        case 1:
            if (g_gameplayState.location.bytes.area != 0)
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (37u - g_mapCellMinZ) + (68u - g_mapCellMinX)].attribute, 0);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (38u - g_mapCellMinZ) + (68u - g_mapCellMinX)].attribute, 0);
            break;
        default:
            if (g_gameplayState.location.bytes.area != 0)
                return;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (37u - g_mapCellMinZ) + (68u - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (38u - g_mapCellMinZ) + (68u - g_mapCellMinX)].attribute, 1);
            break;
    }
}
