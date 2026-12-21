#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1E_StartAndPlayTwinVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void CalbaniaEvent1E_RemoveTwinAndFinish(EventScene *scene);

/* 0x80108858 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1ESteps[] = {
    CalbaniaEvent1E_StartAndPlayTwinVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1E_RemoveTwinAndFinish,
};
