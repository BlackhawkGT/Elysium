#include "event_timeline.h"
#include "game_functions.h"
#include "nino_ruins_event_5f.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent5F_WalkPlayerIn(EventScene *scene);
void NinoRuinsEvent5F_WaitUnderwater(EventScene *scene);
void NinoRuinsEvent5F_WaitAndFinish(EventScene *scene);

/* 0x800FC07C */
EventStep g_ninoRuinsEvent5FUnderwaterTimeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_WalkPlayerIn),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_WaitUnderwater),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_WaitAndFinish),
    EVENT_END,
};

void NinoRuinsEvent5F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800FC104 */
EventSceneStepFunc g_ninoRuinsEvent5FSteps[] = {
    NinoRuinsEvent5F_StartAndPlayVoice,
    RunEventTimelineAndTurnPlayerHead,
    NinoRuinsEvent5F_RemoveMidosusAndFinish,
};
