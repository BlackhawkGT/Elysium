#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent15_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent15_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA6E8 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent15Steps[] = {
    NinoRuinsEvent15_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent15_PlacePlayerAndFinish,
};
