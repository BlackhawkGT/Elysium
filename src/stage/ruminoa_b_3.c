#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "ruminoa_stages.h"

/* 0x800E7898 */
void UpdateRuminoaB_MastersRoom_Story10To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_ruminoaBMastersRoomPeople, 2);
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}
