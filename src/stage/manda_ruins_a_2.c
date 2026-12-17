#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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

/* 0x800E7C98 */
void UpdateMandaRuinsA_Area0_Story5To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute, 2);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute, 2);
        ++state->step;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E779C */
void UpdateMandaRuinsA_Area0_Story4(StageEventState *state)
{
    unsigned step = state->step;

    switch (step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            if (!IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED))
                SpawnStageEntities(g_mandaRuinsAFirstMessageTrigger, 1);
            else
                SpawnStageEntities(g_mandaRuinsASecondMessageTrigger, 1);

            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED)) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute,
                                 2);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute,
                                 2);
                state->step = 2;
            } else {
                state->step = 1;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED)) {
                StartEventScene(EVENT_SCENE_MANDA_RUINS_0F);
                state->phase = 3;
            }
            break;
    }

    if (state->subStep == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_A_DOOR_1_UNLOCKED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->subStep = 1;
    }
    if (state->phase == 0 && IsGameFlagSet(FLAG_MANDA_RUINS_A_DOOR_2_UNLOCKED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->phase = 1;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
