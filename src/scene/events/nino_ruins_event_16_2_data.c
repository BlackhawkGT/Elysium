#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent16_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent16_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA7F0 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent16Steps[] = {
    NinoRuinsEvent16_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent16_PlacePlayerAndFinish,
};
