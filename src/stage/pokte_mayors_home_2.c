#include "game_globals.h"
#include "gameplay_runtime_state.h"
#include "pokte_mayors_home.h"
#include "stage_event_state.h"
#include "world_functions.h"
#include "game_functions.h"


/* 0x800E7350 */
void PreparePokteMayorsHomeArea(void)
{
    SetAreaAutoNav(3, g_pokteMayorsHomeAutoNavTargets, g_pokteMayorsHomeAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    /* Every byte of the quiz's course, question set, step and phases starts at 0xFF. */
    g_gameplayMemory.stage.words[0] = 0xffffffff;
    g_gameplayMemory.stage.words[1] = 0xffffffff;
}
