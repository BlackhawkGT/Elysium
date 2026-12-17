#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2D_StartAndPlayVoice(EventScene *scene);
void SaulKadaRuinsEvent2D_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x800F6D80 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2DSteps[] = {
    SaulKadaRuinsEvent2D_StartAndPlayVoice,
    SaulKadaRuinsEvent2D_RunSkippableTimeline,
    SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_ruins_event_2d_2_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2DSteps, sizeof(g_saulKadaRuinsEvent2DSteps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2DSteps, sizeof(g_saulKadaRuinsEvent2DSteps)},
    {0},
};
