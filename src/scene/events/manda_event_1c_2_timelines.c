#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800FAA20 in DAT/ST31T.BIN */
EventStep g_calbaniaEvent24Timeline[] = { EVENT_STEP(0, 0, 330, CalbaniaEvent24_PlayerTalksWithShu),
                                          EVENT_STEP(0, 1, 90, CalbaniaEvent24_SignalBirdbot),
                                          EVENT_STEP(0, 2, 90, CalbaniaEvent24_PlacePlayerAndSignalShu),
                                          EVENT_STEP(0, 3, 45, CalbaniaEvent24_TurnAroundAndLeaveWithShu), EVENT_END };

/* 0x80108254 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EventStep g_ninoEvent3DTimeline[3] = {
    EVENT_STEP(0, 0, 180, StartPlayerStandAnimation),
    EVENT_STEP(0, 1, 120, DoNothing),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1c_2_timelines[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3DTimeline, sizeof(g_ninoEvent3DTimeline)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3DTimeline, sizeof(g_ninoEvent3DTimeline)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3DTimeline, sizeof(g_ninoEvent3DTimeline)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3DTimeline, sizeof(g_ninoEvent3DTimeline)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24Timeline, sizeof(g_calbaniaEvent24Timeline)},
    {0},
};
