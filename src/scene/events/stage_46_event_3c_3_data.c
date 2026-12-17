#include "scene_event_steps.h"
#include "state_tables.h"

void Stage46Event3C_StartAndPlayVoice(EventScene *scene);
void Stage46Event3C_RunTimelineSkipToWhite(EventScene *scene);
void Stage46Event3C_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800F25B4 */
EventSceneStepFunc g_stage46Event3CSteps[] = {
    Stage46Event3C_StartAndPlayVoice,
    Stage46Event3C_RunTimelineSkipToWhite,
    Stage46Event3C_FadeOutAndRestartMainFlow,
};
