#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "stage_event_state.h"

/* 0x800E723C */
void PrepareStages59To5BArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    SetGameFlag(FLAG_IN_RACE);
    SetGameFlag(FLAG_SELECT_MENU_DISABLED);
    SetGameFlag(0x24e);
}
