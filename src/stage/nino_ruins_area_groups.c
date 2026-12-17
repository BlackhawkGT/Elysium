#include "angles.h"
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
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_state.h"
#include "units.h"
#include "world_units.h"
#include "nino_ruins_stage.h"

/* 0x800E76CC */
void UpdateNinoRuinsB_Area5(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED)) {
            SpawnTriggerGroup(6);
            state->step++;
            return;
        }
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E80D8 */
CONDITIONAL_DISPATCH(UpdateNinoRuinsC_Area13_Story11To20, FLAG_NINO_RUINS_C_DRAINED, 10, 7)

/* The Japanese version starts group 5 without checking the water flag. */
/* 0x800E7A70 */
void UpdateNinoRuinsC_Area8_Story10(StageEventState *state)
{
    if (state->step == 0) {
#if !MML2_REGION_JP
        if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
            SpawnTriggerGroup(11);
            state->step++;
            return;
        }
#endif
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7F80 */
void UpdateNinoRuinsC_Area8_Story11To20(StageEventState *state)
{
    if (state->step == 0) {
#if !MML2_REGION_JP
        if (IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
            SpawnTriggerGroup(11);
            state->step++;
            return;
        }
#endif
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7798 */
void UpdateNinoRuinsB_Area10(StageEventState *state)
{
    if (!IsGameFlagSet(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED)) {
        if ((int16_t)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_B_AREA10_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED)) {
            SpawnTriggerGroup(8);
            state->step++;
            return;
        }
        SpawnTriggerGroup(7);
        state->step++;
    }
}

/* 0x800E7600 */
void UpdateNinoRuinsD_Area5(StageEventState *state)
{
    if (!IsGameFlagSet(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED)) {
        if ((int16_t)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_NINO_RUINS_D_AREA5_BLOCK_DESTROYED);
        }
    }
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(4);
            state->step++;
            return;
        }
        SpawnTriggerGroup(5);
        state->step++;
    }
}

/* 0x800E7588 */
void UpdateNinoRuinsD_Area3(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(2);
            state->step++;
            return;
        }
        SpawnTriggerGroup(3);
        state->step++;
    }
}

/* 0x800E76D0 */
void UpdateNinoRuinsD_Area6(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
            SpawnTriggerGroup(6);
            state->step++;
            return;
        }
        SpawnTriggerGroup(7);
        state->step++;
    }
}
