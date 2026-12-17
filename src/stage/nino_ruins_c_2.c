#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E7824 */
void UpdateNinoRuinsC_Area5_Story10(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(3);
        state->step++;
    }
}

/* 0x800E7E8C */
void UpdateNinoRuinsC_Area5_Story11To20(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_C_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        SpawnTriggerGroup(3);
        state->step++;
    }
}
