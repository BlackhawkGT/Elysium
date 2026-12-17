#include "nino_ruins_event_5f.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent5F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800FC104 */
EventSceneStepFunc g_ninoRuinsEvent5FSteps[] = {
    NinoRuinsEvent5F_StartAndPlayVoice,
    RunEventTimelineAndTurnPlayerHead,
    NinoRuinsEvent5F_RemoveMidosusAndFinish,
};
