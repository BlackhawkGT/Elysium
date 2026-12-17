#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent42_StartAndPlacePlayer(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent42_SpawnHoverGustaffAndFinish(EventScene *scene);

/* 0x80107638 */
EventSceneStepFunc g_saulKadaRuinsEvent42Steps[] = {
    SaulKadaRuinsEvent42_StartAndPlacePlayer,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent42_SpawnHoverGustaffAndFinish,
};
