#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent44_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene);
void SaulKadaRuinsEvent44_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80107AF4 */
EventSceneStepFunc g_saulKadaRuinsEvent44Steps[] = {
    SaulKadaRuinsEvent44_StartAndPlayVoice,
    RunEventTimelineFastFadeOnSkip_NoCueCheck,
    SaulKadaRuinsEvent44_RespawnEntitiesAndFinish,
};
