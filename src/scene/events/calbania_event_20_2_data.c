#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent20_StartAndPlayVoice(EventScene *scene);
void CalbaniaEvent20_RunTimelineAndRaisePlayer(EventScene *scene);
void CalbaniaEvent20_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108BCC in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent20Steps[] = {
    CalbaniaEvent20_StartAndPlayVoice,
    CalbaniaEvent20_RunTimelineAndRaisePlayer,
    CalbaniaEvent20_ChangeAreaAndFinish,
};
