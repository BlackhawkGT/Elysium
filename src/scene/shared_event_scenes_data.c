#include "scalar_types.h"
#include "scene_event_steps.h"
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

/* 0x80107EC8 */
uintptr_t g_eventScene10CameraScript[2] = {
    0,
    0xFFFFFFFF,
};

/* 0x80107ED0 */
EventStep g_eventScene10Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
