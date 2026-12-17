#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3B_LoadAreaAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3B_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108850 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3BSteps[] = {
    NinoEvent3B_LoadAreaAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3B_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3b_3_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSteps, sizeof(g_ninoEvent3BSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSteps, sizeof(g_ninoEvent3BSteps)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSteps, sizeof(g_ninoEvent3BSteps)},
    {0},
};
