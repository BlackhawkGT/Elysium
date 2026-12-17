#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent63_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene);
void SaulKadaRuinsEvent63_SpawnMessageTriggerAndFinish(EventScene *scene);

/* 0x800FB864 */
EventSceneStepFunc g_saulKadaRuinsEvent63Steps[] = {
    SaulKadaRuinsEvent63_StartAndPlacePlayer,
    RunEventTimelineFastFadeOnSkip_NoCueCheck,
    SaulKadaRuinsEvent63_SpawnMessageTriggerAndFinish,
};
