#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x80108404 in DAT/ST1802T.BIN */
EventStep g_ninoEvent3ATimeline[] = {
    EVENT_STEP(0, 0, 444, NinoEvent3A_StepForwardAndChangeArea),
    EVENT_STEP(0, 1, 200, NinoEvent3A_RaisePlayerAndChangeArea),
    EVENT_STEP(0, 2, 190, NinoEvent3A_HidePlayerAndChangeArea),
    EVENT_STEP(0, 3, 115, NinoEvent3A_FireStreaksAndChangeArea),
    EVENT_STEP(0, 4, 250, NinoEvent3A_ShowPlayerTalkingAndFadeOut),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3a_timelines[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ATimeline, sizeof(g_ninoEvent3ATimeline)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ATimeline, sizeof(g_ninoEvent3ATimeline)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ATimeline, sizeof(g_ninoEvent3ATimeline)},
    {0},
};
