#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent15_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent15_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA6E8 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent15Steps[] = {
    NinoRuinsEvent15_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent15_PlacePlayerAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_15_2_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15Steps, sizeof(g_ninoRuinsEvent15Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15Steps, sizeof(g_ninoRuinsEvent15Steps)},
    {0},
};
