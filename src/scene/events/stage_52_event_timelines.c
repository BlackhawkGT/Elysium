#include "event_timeline.h"
#include "game_functions.h"
#include "stage52_scene_steps.h"

/* 0x800FA160 */
EventStep g_stage52EventTimeline[] = { EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage52EventCue0),
                                       EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage52EventCue1),
                                       EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage52EventCue2),
                                       EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, Stage52EventCue3),
                                       EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, Stage52EventCue4),
                                       EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, Stage52EventCue5),
                                       EVENT_END };
