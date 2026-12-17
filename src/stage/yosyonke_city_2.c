#include "ps1_libgpu.h"
#include "angles.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "draw_env.h"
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
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "packet_tags.h"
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

/* 0x800E76B0 */
void ApplyYosyonkeStoryChanges(void)
{
    GameplayState *state = &g_gameplayState;
    ScreenRect rect;
    uint32_t *pkt;
    uint32_t *ot;
    if (state->storyProgress >= 15) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (48 - g_mapCellMinZ) + (71 - g_mapCellMinX)].attribute, 1);
        if (state->storyProgress >= 16) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (50 - g_mapCellMinZ) + (73 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (49 - g_mapCellMinZ) + (74 - g_mapCellMinX)].attribute, 1);
        }
        pkt = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[7];
        rect.x = 752;
        rect.y = 480;
        rect.w = state->storyProgress >= 16 ? 10 : 4;
        rect.h = 32;
        SetDrawMove((DR_MOVE *)pkt, &rect, 814, 192);
        *pkt = *ot | 0x5000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        pkt += 6;
        g_nextPacket = pkt;
    }
}
