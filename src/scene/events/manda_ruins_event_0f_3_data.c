#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent0F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void MandaRuinsEvent0F_ChangeStageAndFinish(EventScene *scene);

/* 0x80108A54 */
EventSceneStepFunc g_mandaRuinsEvent0FSteps[] = {
    MandaRuinsEvent0F_StartAndPlayVoice,
    RunEventTimelineWithActorCues,
    MandaRuinsEvent0F_ChangeStageAndFinish,
};
