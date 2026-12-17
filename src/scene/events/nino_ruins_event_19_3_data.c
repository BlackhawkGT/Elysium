#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent19_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent19_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FAB08 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent19Steps[] = {
    NinoRuinsEvent19_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent19_PlacePlayerAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_19_3_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19Steps, sizeof(g_ninoRuinsEvent19Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19Steps, sizeof(g_ninoRuinsEvent19Steps)},
    {0},
};
