#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2E_StartAndPlacePlayer(EventScene *scene);
void SaulKadaRuinsEvent2E_RunTimeline(EventScene *scene);
void SaulKadaRuinsEvent2E_SpawnEnemiesAndFinish(EventScene *scene);

/* 0x801013F0 */
EventSceneStepFunc g_saulKadaRuinsEvent2ESteps[] = {
    SaulKadaRuinsEvent2E_StartAndPlacePlayer,
    SaulKadaRuinsEvent2E_RunTimeline,
    SaulKadaRuinsEvent2E_SpawnEnemiesAndFinish,
};
