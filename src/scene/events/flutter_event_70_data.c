#include "scene_event_steps.h"

void FlutterEvent70_StartAndPlacePlayer(EventScene *scene);
void RunSkippableEventTimeline(EventScene *scene);
void FlutterEvent70_MarkSeenAndFinish(EventScene *scene);

/* 0x800E9078 */
EventSceneStepFunc g_flutterEvent70Steps[3] = {
    FlutterEvent70_StartAndPlacePlayer,
    RunSkippableEventTimeline,
    FlutterEvent70_MarkSeenAndFinish,
};
