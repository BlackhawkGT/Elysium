#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x80108440 */
int16_t g_ninoEvent3AStreakStarts[3][4] = {
    { -134, -228, 277, 0 },
    { -134, -228, 226, 0 },
    { -134, -228, 180, 0 },
};

/* 0x80108458 */
int16_t g_ninoEvent3AStreakEnds[3][4] = {
    { -801, -358, 277, 0 },
    { -801, -358, 226, 0 },
    { -801, -358, 180, 0 },
};

void NinoEvent3A_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3A_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108434 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3ASteps[] = {
    NinoEvent3A_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3A_ChangeAreaAndFinish,
};
