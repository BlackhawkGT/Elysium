#include "event_timeline.h"
#include "game_functions.h"

void CalbaniaEvent10_Part0Cue0(EventScene *scene);
void CalbaniaEvent10_Part0Cue1(EventScene *scene);
void CalbaniaEvent10_Part0Cue2(EventScene *scene);

/* 0x800F1E34 */
EventStep g_calbaniaEvent10Timeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent10_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent10_Part0Cue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent10_Part0Cue2),
    EVENT_END,
};
