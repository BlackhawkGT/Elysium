#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent39_ChangeAreaAndStart(EventScene *scene);
void NinoEvent39_RunSkippableTimeline(EventScene *scene);
void NinoEvent39_ChangeAreaAndFinish(EventScene *scene);

/* 0x801080EC in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent39Steps[] = {
    NinoEvent39_ChangeAreaAndStart,
    NinoEvent39_RunSkippableTimeline,
    NinoEvent39_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_39_3_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Steps, sizeof(g_ninoEvent39Steps)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Steps, sizeof(g_ninoEvent39Steps)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Steps, sizeof(g_ninoEvent39Steps)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Steps, sizeof(g_ninoEvent39Steps)},
    {0},
};
