#include "scene_event_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void BeginEventSceneAndStopPlayer(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishEventAndReleasePlayer(EventScene *scene);

/* 0x800F2F68 in DAT/ST11T.BIN */
EventSceneStepFunc g_eventScene13Steps[3] = {
    BeginEventSceneAndStopPlayer,
    RunEventSceneTimeline,
    FinishEventAndReleasePlayer,
};

/* 0x800FFE68 in DAT/ST1902T.BIN */
uintptr_t g_eventScene8CameraScript[2] = {
    0,
    0xFFFFFFFF,
};

/* 0x800FFE70 in DAT/ST1902T.BIN */
EventStep g_eventScene8Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_shared_event_scenes_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST09T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0BT.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0DT.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0E01T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0E02T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0ET.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1001T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST10T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1101T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST11T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1902T.BIN", (void *)&g_eventScene8CameraScript, sizeof(g_eventScene8CameraScript)},
    {"DAT/ST1902T.BIN", (void *)&g_eventScene8Timeline, sizeof(g_eventScene8Timeline)},
    {"DAT/ST19T.BIN", (void *)&g_eventScene8CameraScript, sizeof(g_eventScene8CameraScript)},
    {"DAT/ST19T.BIN", (void *)&g_eventScene8Timeline, sizeof(g_eventScene8Timeline)},
    {"DAT/ST1D01T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1DT.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1F01T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1F02T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST1FT.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST21T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST22T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST23T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST24T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST2502T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST25T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene8CameraScript, sizeof(g_eventScene8CameraScript)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene8Timeline, sizeof(g_eventScene8Timeline)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene8CameraScript, sizeof(g_eventScene8CameraScript)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene8Timeline, sizeof(g_eventScene8Timeline)},
    {"DAT/ST48T.BIN", (void *)&g_eventScene13Steps, sizeof(g_eventScene13Steps)},
    {0},
};
