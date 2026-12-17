#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent0E_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void MandaRuinsEvent0E_LoadSceneDataAndFinish(EventScene *scene);

/* 0x80107174 */
EventSceneStepFunc g_mandaRuinsEvent0ESteps[] = {
    MandaRuinsEvent0E_StartAndPlacePlayer,
    RunEventTimelineDimOnSkip,
    MandaRuinsEvent0E_LoadSceneDataAndFinish,
};
