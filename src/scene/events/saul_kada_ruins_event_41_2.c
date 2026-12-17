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

/* 0x800FD968 */
void SaulKadaRuinsEvent41_MovePlayerAside(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfa800000;
        player->rotation.heading = 3072;
        scene->phase++;
    }
    if (scene->cueTime == 150) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800FD878 */
void SaulKadaRuinsEvent41_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfb000000;
        player->position.components.y.value = 0;
        player->position.components.z.value = 0x3600000;
        player->rotation.heading = 3712;
        scene->phase++;
    }
    if (scene->cueTime == 245) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800FD6E8 */
void SaulKadaRuinsEvent41_SetMapPiecesAndStartEffect(EventScene *scene)
{
    if (scene->cueTime == 1) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
        scene->entitiesData.headers[2]->state = 2;
    }
}
