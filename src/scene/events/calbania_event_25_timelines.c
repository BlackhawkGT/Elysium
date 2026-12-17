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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_25_timelines[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25Timeline, sizeof(g_calbaniaEvent25Timeline)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25Timeline, sizeof(g_calbaniaEvent25Timeline)},
    {0},
};
