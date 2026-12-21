#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void CalbaniaEvent1F_RemovePairAndFinish(EventScene *scene);

/* 0x80108A48 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1FSteps[] = {
    CalbaniaEvent1F_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1F_RemovePairAndFinish,
};
