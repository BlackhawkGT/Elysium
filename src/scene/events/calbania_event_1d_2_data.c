#include "game_functions.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1D_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x80108750 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1DSteps[] = {
    CalbaniaEvent1D_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1D_RemoveTwinsAndFinish,
};
