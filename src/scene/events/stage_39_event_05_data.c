#include "scene_event_steps.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_39_event_05_data[] = {
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05AnswerVoices, sizeof(g_stage39Event05AnswerVoices)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Steps, sizeof(g_stage39Event05Steps)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05AnswerVoices, sizeof(g_stage39Event05AnswerVoices)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Steps, sizeof(g_stage39Event05Steps)},
    {0},
};
