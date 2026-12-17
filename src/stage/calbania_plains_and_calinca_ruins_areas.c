#include "calbania_plains_stage.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "calinca_ruins_stage.h"
#include "stage_event_state.h"
#include "item_ids.h"
#include "items.h"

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

/* 0x800E7368 */
void PrepareCalincaRuinsA_Area(void)
{
    unsigned hasKey = 0;
    int slot;
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BARRIER_KEY))
        hasKey = 1;
    slot = g_calincaRuinsAAreaCountingGroups[g_currentArea][hasKey];
    if (slot >= 0)
        SpawnCountingGroup(slot);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* 0x800E733C */
void PrepareCalincaRuinsB_Area(void)
{
    unsigned flagSet = 0;
    int slot;
    if (IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED))
        flagSet = 1;
    slot = g_calincaRuinsBAreaCountingGroups[g_currentArea][flagSet];
    if (slot >= 0)
        SpawnCountingGroup(slot);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}
