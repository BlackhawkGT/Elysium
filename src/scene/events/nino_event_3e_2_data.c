#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3E_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent3E_ChangeStageAndFinish(EventScene *scene);

/* 0x801083FC in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent3ESteps[] = {
    NinoEvent3E_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    NinoEvent3E_ChangeStageAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3e_2_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESteps, sizeof(g_ninoEvent3ESteps)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESteps, sizeof(g_ninoEvent3ESteps)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESteps, sizeof(g_ninoEvent3ESteps)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESteps, sizeof(g_ninoEvent3ESteps)},
    {0},
};
