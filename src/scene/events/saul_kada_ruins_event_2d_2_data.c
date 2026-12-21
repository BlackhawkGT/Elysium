#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2D_StartAndPlayVoice(EventScene *scene);
void SaulKadaRuinsEvent2D_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x800F6D80 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2DSteps[] = {
    SaulKadaRuinsEvent2D_StartAndPlayVoice,
    SaulKadaRuinsEvent2D_RunSkippableTimeline,
    SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish,
};
