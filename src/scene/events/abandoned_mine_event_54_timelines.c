#include "event_timeline.h"
#include "game_functions.h"
#include "mine_saul_scene_entries.h"

/* 0x80101A3C */
EventStep g_abandonedMineEvent54Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, AbandonedMineEvent54_WalkInAndStop),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, AbandonedMineEvent54_TurnPlayerAndHead),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, AbandonedMineEvent54_CallToRollAndWalkOver),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, AbandonedMineEvent54_PlacePlayerAndWalkIn),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, AbandonedMineEvent54_TalkWithRollAndJoe),
    EVENT_END,
};
