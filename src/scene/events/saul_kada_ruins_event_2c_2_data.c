#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2C_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineNoFadeOnSkip(EventScene *scene);
void SaulKadaRuinsEvent2C_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x8010126C */
EventSceneStepFunc g_saulKadaRuinsEvent2CSteps[] = {
    SaulKadaRuinsEvent2C_StartAndPlacePlayer,
    RunEventTimelineNoFadeOnSkip,
    SaulKadaRuinsEvent2C_RespawnEntitiesAndFinish,
};
