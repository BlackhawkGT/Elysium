#include "scalar_types.h"
#include "scene_event_steps.h"

void Stage39Event05_LoadVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void Stage39Event05_ChangeAreaAndFinish(EventScene *scene);

/* 0x800F1FA4 */
EventSceneStepFunc g_stage39Event05Steps[3] = {
    Stage39Event05_LoadVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    Stage39Event05_ChangeAreaAndFinish,
};

/* 0x800F1FB0 */
uint32_t g_stage39Event05AnswerVoices[4] = {
    21,
    22,
    23,
    24,
};
