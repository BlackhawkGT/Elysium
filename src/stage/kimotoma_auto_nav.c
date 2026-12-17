#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "kimotoma_auto_nav.h"
#include "stage_event_state.h"

/* 0x800E79B4 */
void PrepareKimotomaArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.storyProgress < 13)
        SetAreaAutoNav(6, g_kimotomaEarlyAutoNavAreas, g_kimotomaEarlyAutoNavExits);
    else
        SetAreaAutoNav(6, g_kimotomaLateAutoNavAreas, g_kimotomaLateAutoNavExits);
}
