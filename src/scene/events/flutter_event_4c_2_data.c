#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void FlutterEvent4C_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800F0124 */
EventSceneStepFunc g_flutterEvent4CSteps[] = {
    FlutterEvent4C_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    FlutterEvent4C_ChangeAreaAndFinish,
};
