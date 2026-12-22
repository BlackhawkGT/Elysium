#include "calbania_plains_stage.h"
#include "calinca_ruins_stage.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "stage_event_state.h"

/* 0x800E7354 */
void PrepareCalbaniaPlainsArea(void)
{
    unsigned progress = g_gameplayState.storyProgress;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (progress < 17)
        SetAreaAutoNav(5, g_calbaniaPlainsAEarlyAutoNavAreas, g_calbaniaPlainsAEarlyAutoNavExits);
    else
        SetAreaAutoNav(5, g_calbaniaPlainsALateAutoNavAreas, g_calbaniaPlainsALateAutoNavExits);
}
