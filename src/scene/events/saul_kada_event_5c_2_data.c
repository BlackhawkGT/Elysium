#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void SaulKadaEvent5C_StartAndPlayVoice(EventScene *scene);
void SaulKadaEvent5C_RunSkippableTimeline(EventScene *scene);

/* 0x800FE20C */
EventSceneStepFunc g_saulKadaEvent5CSteps[] = {
    SaulKadaEvent5C_StartAndPlayVoice,
    SaulKadaEvent5C_RunSkippableTimeline,
    SaulKadaEvent5C_PlacePlayerAndFinish,
};
