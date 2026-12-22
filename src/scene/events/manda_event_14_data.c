#include "scene_event_steps.h"
#include "state_tables.h"

void MandaEvent14_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void MandaEvent14_ChangeAreaAndFinish(EventScene *scene);

/* 0x800F48BC */
EventSceneStepFunc g_mandaEvent14Steps[] = {
    MandaEvent14_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    MandaEvent14_ChangeAreaAndFinish,
};
