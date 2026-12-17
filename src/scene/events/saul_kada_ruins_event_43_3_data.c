#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent43_LoadVoiceAndStart(EventScene *scene);
void SaulKadaRuinsEvent43_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent43_LoadDataAndFinish(EventScene *scene);

/* 0x80107844 */
EventSceneStepFunc g_saulKadaRuinsEvent43Steps[] = {
    SaulKadaRuinsEvent43_LoadVoiceAndStart,
    SaulKadaRuinsEvent43_RunSkippableTimeline,
    SaulKadaRuinsEvent43_LoadDataAndFinish,
};
