#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent21_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void CalbaniaEvent21_ChangeStageAndFinish(EventScene *scene);

/* 0x80102DEC in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent21Steps[] = {
    CalbaniaEvent21_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent21_ChangeStageAndFinish,
};
