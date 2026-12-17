#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2F_SpawnWojigaironAndStart(EventScene *scene);
void SaulKadaRuinsEvent2F_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2F_LoadEntitiesAndFinish(EventScene *scene);

/* 0x800F6F50 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2FSteps[] = {
    SaulKadaRuinsEvent2F_SpawnWojigaironAndStart,
    SaulKadaRuinsEvent2F_RunSkippableTimeline,
    SaulKadaRuinsEvent2F_LoadEntitiesAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_ruins_event_2f_3_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2FSteps, sizeof(g_saulKadaRuinsEvent2FSteps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2FSteps, sizeof(g_saulKadaRuinsEvent2FSteps)},
    {0},
};
