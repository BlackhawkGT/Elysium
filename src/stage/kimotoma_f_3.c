#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "random.h"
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
#include "game_bin_gameplay.h"

/* 0x800E8508 */
void UpdateKimotomaF_RuinGate_Story12(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_RUIN_GATE_SCENE_SEEN);
            if (flagSet == 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_5D);
                SetGameFlag(FLAG_KIMOTOMA_RUIN_GATE_SCENE_SEEN);
            }
            state->step++;
            break;
        case 1:
            flagSet = IsGameFlagSet(FLAG_BLITZKRIEG_DEFEATED);
            if (flagSet != 0) {
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_SAUL_KADA_5E);
                SetGameFlag(FLAG_BLITZKRIEG_DEFEATED);
                state->step++;
            }
            break;
        case 2:
            SetAreaAutoNav(6, g_kimotomaRuinGateAutoNavTargets, &g_kimotomaRuinGateAutoNavExits);
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            ClearGameFlag(FLAG_DOOR_LOCKED(2));
            SpawnStageEntities(g_kimotomaRuinGateStory12Entities, 3);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            state->step++;
            break;
    }
}
