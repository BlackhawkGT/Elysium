#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent17_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent17_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA948 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent17Steps[] = {
    NinoRuinsEvent17_StartAndHoldPlayer,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent17_PlacePlayerAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_17_3_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17Steps, sizeof(g_ninoRuinsEvent17Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17Steps, sizeof(g_ninoRuinsEvent17Steps)},
    {0},
};
