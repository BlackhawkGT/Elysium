#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent25_PlayVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void CalbaniaEvent25_ChangeAreaAndFinish(EventScene *scene);

/* 0x801033D4 in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent25Steps[] = {
    CalbaniaEvent25_PlayVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent25_ChangeAreaAndFinish,
};
