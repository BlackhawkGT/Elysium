#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent32_StartAndHidePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent32_ChangeAreaAndFinish(EventScene *scene);

/* 0x80101B78 in DAT/ST1902T.BIN */
EventSceneStepFunc g_ninoEvent32Steps[] = {
    NinoEvent32_StartAndHidePlayer,
    RunEventTimelineDimOnSkip,
    NinoEvent32_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_32_3_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Steps, sizeof(g_ninoEvent32Steps)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Steps, sizeof(g_ninoEvent32Steps)},
    {0},
};
