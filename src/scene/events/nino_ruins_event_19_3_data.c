#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent19_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent19_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FAB08 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent19Steps[] = {
    NinoRuinsEvent19_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent19_PlacePlayerAndFinish,
};
