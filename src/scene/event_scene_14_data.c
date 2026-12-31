#include "event_scene.h"
#include "event_scene_14.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "state_tables.h"

extern SceneWord g_eventScene14CameraScript0[];
extern SceneWord g_eventScene14CameraScript1[];
extern SceneWord g_eventScene14CameraScript2[];
extern SceneWord g_eventScene14CameraScript3[];

/* 0x800F0BDC in DAT/ST58T.BIN */
/* 0x800F15F0 in DAT/ST0BT.BIN */
SceneWord *g_eventScene14Timelines[4] = {
    g_eventScene14CameraScript0,
    g_eventScene14CameraScript1,
    g_eventScene14CameraScript2,
    g_eventScene14CameraScript3,
};

/* 0x800F0BEC in DAT/ST58T.BIN */
/* 0x80101504 in DAT/ST0FT.BIN */
EventStep g_eventScene14SharedTimeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, EventScene14_MovePlayerToModel),
    EVENT_END,
};

void StartEventScene14(EventScene *scene);
void RunSkippableEventTimeline(EventScene *scene);
void FinishEventAfterAreaChange(EventScene *scene);

/* 0x800F1610 in DAT/ST0BT.BIN */
EventSceneStepFunc g_eventScene14Steps[] = {
    StartEventScene14,
    RunSkippableEventTimeline,
    FinishEventAfterAreaChange,
};
