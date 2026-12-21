#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent17_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent17_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA948 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent17Steps[] = {
    NinoRuinsEvent17_StartAndHoldPlayer,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent17_PlacePlayerAndFinish,
};
