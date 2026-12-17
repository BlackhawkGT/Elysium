#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaEvent5E_StartAndPlayVoice(EventScene *scene);
void SaulKadaEvent5E_RunSkippableTimeline(EventScene *scene);
void SaulKadaEvent5E_SwapModelsAndFinish(EventScene *scene);

/* 0x800FE39C in DAT/ST3C01T.BIN */
EventSceneStepFunc g_saulKadaEvent5ESteps[] = {
    SaulKadaEvent5E_StartAndPlayVoice,
    SaulKadaEvent5E_RunSkippableTimeline,
    SaulKadaEvent5E_SwapModelsAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_event_5e_2_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESteps, sizeof(g_saulKadaEvent5ESteps)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESteps, sizeof(g_saulKadaEvent5ESteps)},
    {0},
};
