#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x801033A4 in DAT/ST3001T.BIN */
EventStep g_calbaniaEvent25Timeline[] = {
    EVENT_STEP(0, 0, 30, CalbaniaEvent25_MovePlayerForward),
    EVENT_STEP(0, 1, 900, CalbaniaEvent25_WalkInAndSwitchArea),
    EVENT_STEP(0, 2, 900, CalbaniaEvent25_HidePlayerAndSignalBirdbots),
    EVENT_STEP(0, 3, 80, CalbaniaEvent25_ShowPlayerAndPlaceShu),
    EVENT_STEP(0, 4, 495, CalbaniaEvent25_PlayerTalksWithShu),
    EVENT_END,
};
