#include "event_timeline.h"
#include "game_functions.h"
#include "scene_event_steps.h"
#include "state_tables.h"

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

void CalbaniaEvent10_StartAndPlacePlayer(EventScene *scene);
void CalbaniaEvent10_RunTimeline(EventScene *scene);
void CalbaniaEvent10_RemoveEntitiesAndFinish(EventScene *scene);

/* 0x800F1E9C */
EventSceneStepFunc g_calbaniaEvent10Steps[] = {
    CalbaniaEvent10_StartAndPlacePlayer,
    CalbaniaEvent10_RunTimeline,
    CalbaniaEvent10_RemoveEntitiesAndFinish,
};
