#include "event_timeline.h"
#include "game_functions.h"

void CalbaniaEvent11_Part0Cue0(EventScene *scene);
void CalbaniaEvent11_Part0Cue1(EventScene *scene);
void CalbaniaEvent11_Part0Cue2(EventScene *scene);
void CalbaniaEvent11_Part0Cue3(EventScene *scene);
void CalbaniaEvent11_Part0Cue4(EventScene *scene);

/* 0x800F1FF8 */
EventStep g_calbaniaEvent11Timeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue4),
    EVENT_END,
};
