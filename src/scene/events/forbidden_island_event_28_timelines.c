#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800FD140 in DAT/ST1D01T.BIN */
EventStep g_forbiddenIslandEvent28Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, ForbiddenIslandEvent28_QuakeAndShowMessage),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, ForbiddenIslandEvent28_BlowPlayerBack),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, ForbiddenIslandEvent28_LandPlayerAmidDebris),
    EVENT_STEP(1, 1, EVENT_UNTIL_TOLD, ForbiddenIslandEvent28_SignalActorAndWait), EVENT_END
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_28_timelines[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28Timeline, sizeof(g_forbiddenIslandEvent28Timeline)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28Timeline, sizeof(g_forbiddenIslandEvent28Timeline)},
    {0},
};
