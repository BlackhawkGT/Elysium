#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent16_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent16_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA7F0 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent16Steps[] = {
    NinoRuinsEvent16_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent16_PlacePlayerAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_16_2_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent16Steps, sizeof(g_ninoRuinsEvent16Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent16Steps, sizeof(g_ninoRuinsEvent16Steps)},
    {0},
};
