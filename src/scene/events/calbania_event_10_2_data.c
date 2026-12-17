#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent10_StartAndPlacePlayer(EventScene *scene);
void CalbaniaEvent10_RunTimeline(EventScene *scene);
void CalbaniaEvent10_RemoveEntitiesAndFinish(EventScene *scene);

/* 0x800F1E9C */
EventSceneStepFunc g_calbaniaEvent10Steps[] = {
    CalbaniaEvent10_StartAndPlacePlayer,
    CalbaniaEvent10_RunTimeline,
    CalbaniaEvent10_RemoveEntitiesAndFinish,
};
