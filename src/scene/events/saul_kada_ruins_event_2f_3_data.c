#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2F_SpawnWojigaironAndStart(EventScene *scene);
void SaulKadaRuinsEvent2F_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2F_LoadEntitiesAndFinish(EventScene *scene);

/* 0x800F6F50 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2FSteps[] = {
    SaulKadaRuinsEvent2F_SpawnWojigaironAndStart,
    SaulKadaRuinsEvent2F_RunSkippableTimeline,
    SaulKadaRuinsEvent2F_LoadEntitiesAndFinish,
};
