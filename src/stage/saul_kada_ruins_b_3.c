#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "saul_kada_ruins_abc.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "weapon.h"
#include "world_functions.h"

/* 0x800E81E0 */
void UpdateSaulKadaRuinsB_Area2_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(4));
        SpawnStageEntities(g_saulKadaRuinsBArea2Flames, 1);
        SpawnStageEntities(g_saulKadaRuinsBArea2Flames + 1, 1);
        state->step++;
    }
}
