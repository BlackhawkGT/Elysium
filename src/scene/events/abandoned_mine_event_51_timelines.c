#include "abandoned_mine_scene_steps.h"
#include "event_timeline.h"
#include "game_functions.h"

/* 0x801017D8 */
EventStep g_abandonedMineEvent51Timeline[] = {
    EVENT_STEP(0, 0, 80, AbandonedMineEvent51_WalkPlayerForward),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, AbandonedMineEvent51_StopAndTurnPlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, AbandonedMineEvent51_StartWalkingToJoe),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, AbandonedMineEvent51_TalkWithInjuredJoe),
    EVENT_END,
};
