#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3A_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3A_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108434 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3ASteps[] = {
    NinoEvent3A_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3A_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3a_3_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASteps, sizeof(g_ninoEvent3ASteps)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASteps, sizeof(g_ninoEvent3ASteps)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASteps, sizeof(g_ninoEvent3ASteps)},
    {0},
};
