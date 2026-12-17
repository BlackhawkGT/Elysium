#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaEvent5D_StartAndHidePlayer(EventScene *scene);
void SaulKadaEvent5D_RunSkippableTimeline(EventScene *scene);
void SaulKadaEvent5D_SpawnBlitzkriegAndFinish(EventScene *scene);

/* 0x800FE23C in DAT/ST3C01T.BIN */
EventSceneStepFunc g_saulKadaEvent5DSteps[] = {
    SaulKadaEvent5D_StartAndHidePlayer,
    SaulKadaEvent5D_RunSkippableTimeline,
    SaulKadaEvent5D_SpawnBlitzkriegAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_event_5d_3_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5DSteps, sizeof(g_saulKadaEvent5DSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5DSteps, sizeof(g_saulKadaEvent5DSteps)},
    {0},
};
