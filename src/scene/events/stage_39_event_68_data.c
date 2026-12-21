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
