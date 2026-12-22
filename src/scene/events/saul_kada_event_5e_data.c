#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaEvent5E_StartAndPlayVoice(EventScene *scene);
void SaulKadaEvent5E_RunSkippableTimeline(EventScene *scene);
void SaulKadaEvent5E_SwapModelsAndFinish(EventScene *scene);

/* 0x800FE39C in DAT/ST3C01T.BIN */
EventSceneStepFunc g_saulKadaEvent5ESteps[] = {
    SaulKadaEvent5E_StartAndPlayVoice,
    SaulKadaEvent5E_RunSkippableTimeline,
    SaulKadaEvent5E_SwapModelsAndFinish,
};
