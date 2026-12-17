#include "scene_event_steps.h"

void StartDoorScene0(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishDoorScene0(EventScene *scene);

/* 0x800EFBEC in DAT/ST1AT.BIN (US 0x800EFEF8) */
EventSceneStepFunc g_doorScene0Steps[3] = {
    StartDoorScene0,
    RunEventSceneTimeline,
    FinishDoorScene0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_9_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST05T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST06T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST07T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST08T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST0AT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST15T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST16T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1703T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1704T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1706T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST17T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1ET.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1F01T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1F02T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST1FT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST20T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST2502T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST25T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST3001T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST30T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST31T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST32T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene0Steps, sizeof(g_doorScene0Steps)},
    {0},
};
