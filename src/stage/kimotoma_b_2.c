#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "stage_controller_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"

/* The last flag pair is processed with the counter at zero. */
/* 0x800E7B1C */
void UpdateKimotomaB_Area1(StageEventState *state)
{
    short life;
    uint32_t pairsLeft;
    uint16_t *flagPair;
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            flagPair = g_kimotomaBArea1DefeatFlags[0];
            pairsLeft = 5;
            do {
                if (IsGameFlagSet(flagPair[1]) != 0) {
                    SetStageFlag(flagPair[0]);
                }
                flagPair += 2;
            } while (pairsLeft-- > 0);
            SpawnCountingGroup(1);
            if (IsGameFlagSet(FLAG_KIMOTOMA_B_AREA1_ENEMIES_DEFEATED) == 0) {
                RestoreAudioChannelLevels(4, 546, 0);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_A_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 1);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_B_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 1);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_C_DESTROYED) != 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                 1);
            }
            state->step++;
            break;
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_B_AREA1_ENEMIES_DEFEATED) == 0) {
        if (GetCountingGroupAlive() == 0) {
            SetGameFlag(FLAG_KIMOTOMA_B_AREA1_ENEMIES_DEFEATED);
            FadeAudioChannelsToLevel(4, 273, 0, 0);
        }
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_A_DESTROYED) == 0) {
        life = GetMapPieceLife(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute);
        if (life < 0) {
            SetGameFlag(FLAG_KIMOTOMA_B_PIECE_A_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_B_DESTROYED) == 0) {
        life = GetMapPieceLife(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute);
        if (life < 0) {
            SetGameFlag(FLAG_KIMOTOMA_B_PIECE_B_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_B_PIECE_C_DESTROYED) == 0) {
        life = GetMapPieceLife(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute);
        if (life < 0) {
            SetGameFlag(FLAG_KIMOTOMA_B_PIECE_C_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        flagPair = g_kimotomaBArea1DefeatFlags[0];
        pairsLeft = 5;
        do {
            if (IsStageFlagSet(flagPair[0]) != 0) {
                SetGameFlag(flagPair[1]);
            }
            flagPair += 2;
        } while (pairsLeft-- > 0);
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800F0978 */
/* Stage flag and game flag for each of the six enemies. */
uint16_t g_kimotomaBArea1DefeatFlags[6][2] = {
    /* 0 */ { 0x2, 0x5B5 },
    /* 1 */ { 0x3, 0x5B6 },
    /* 2 */ { 0x4, 0x5B7 },
    /* 3 */ { 0x5, 0x5B8 },
    /* 4 */ { 0x6, 0x5B9 },
    /* 5 */ { 0x7, 0x5BA },
};
