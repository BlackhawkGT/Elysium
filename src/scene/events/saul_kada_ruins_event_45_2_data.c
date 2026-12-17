#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent45_StartAndPlayVoice(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent45_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80107CE0 */
EventSceneStepFunc g_saulKadaRuinsEvent45Steps[] = {
    SaulKadaRuinsEvent45_StartAndPlayVoice,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent45_RespawnEntitiesAndFinish,
};
