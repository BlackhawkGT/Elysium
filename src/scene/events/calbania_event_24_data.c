#include "scene_event_steps.h"

void CalbaniaEvent24_StartAndPlayVoice(EventScene *scene);
void CalbaniaEvent24_ChangeStageAndFinish(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);

/* 0x800FAA48 */
EventSceneStepFunc g_calbaniaEvent24Steps[3] = {
    CalbaniaEvent24_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent24_ChangeStageAndFinish,
};

/* 0x800FAA54 */
/* Padding so the next variable starts on an 8-byte boundary; it holds a leftover instruction in each version. */
#if MML2_REGION_JP
uint32_t g_calbaniaEvent24StepsPadding = 0x488FB500;
#else
uint32_t g_calbaniaEvent24StepsPadding = 0x24420020;
#endif
