#include "scene_event_steps.h"
#include "state_tables.h"

void MandaEvent1B_StartAndPlayVoice(EventScene *scene);
void MandaEvent1B_RunTimelineAndAnimatePlayerFace(EventScene *scene);
void MandaEvent1B_ChangeAreaAndSetMapPieces(EventScene *scene);

/* 0x800FC2AC in DAT/ST2502T.BIN */
EventSceneStepFunc g_mandaEvent1BSteps[] = {
    MandaEvent1B_StartAndPlayVoice,
    MandaEvent1B_RunTimelineAndAnimatePlayerFace,
    MandaEvent1B_ChangeAreaAndSetMapPieces,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1b_3_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BSteps, sizeof(g_mandaEvent1BSteps)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BSteps, sizeof(g_mandaEvent1BSteps)},
    {0},
};
