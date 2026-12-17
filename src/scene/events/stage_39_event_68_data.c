#include "scene_event_steps.h"

void Stage39Event68_LoadVoiceAndStart(EventScene *scene);
void Stage39Event68_RunTimelineThenFadeOut(EventScene *scene);
void Stage39Event68_ChangeAreaAndFinish(EventScene *scene);

/* 0x800F204C */
EventSceneStepFunc g_stage39Event68Steps[3] = {
    Stage39Event68_LoadVoiceAndStart,
    Stage39Event68_RunTimelineThenFadeOut,
    Stage39Event68_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_39_event_68_data[] = {
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event68Steps, sizeof(g_stage39Event68Steps)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event68Steps, sizeof(g_stage39Event68Steps)},
    {0},
};
