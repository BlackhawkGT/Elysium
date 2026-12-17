#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent47_StartAndSpawnEntities(EventScene *scene);
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene);
void SaulKadaRuinsEvent47_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80108040 */
EventSceneStepFunc g_saulKadaRuinsEvent47Steps[] = {
    SaulKadaRuinsEvent47_StartAndSpawnEntities,
    RunEventTimelineFastFadeOnSkip_NoCueCheck,
    SaulKadaRuinsEvent47_RespawnEntitiesAndFinish,
};
