#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent23_FadeInAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalbaniaEvent23_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA850 */
EventSceneStepFunc g_calbaniaEvent23Steps[] = {
    CalbaniaEvent23_FadeInAndPlayVoice,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalbaniaEvent23_PlacePlayerAndFinish,
};
