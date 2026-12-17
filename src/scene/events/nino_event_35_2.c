#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FB214 */
void NinoEvent35_SetMapPieceAndTurnPlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        Player *player;
        int index = g_mapCellCountX * (58 - g_mapCellMinZ) + (61 - g_mapCellMinX);
        SetMapPieceState(g_mapCells[index].attribute, 1);
        player = &g_player;
        EVENT_RESET_CUE_PHASES(scene);
        player->rotation.heading += 2048;
        SetEyeAnimation(&scene->playerFace, 0, 0);
        SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}
