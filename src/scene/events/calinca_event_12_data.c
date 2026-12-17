#include "event_timeline.h"
#include "game_functions.h"

void CalincaEvent12_Part0Cue0(EventScene *scene);

/* 0x800ECE2C */
EventStep g_calincaEvent12Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent12_Part0Cue0),
    EVENT_END,
};
