#include "event_scene_8.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void StartDoorScene1(EventScene *scene);
void FinishDoorScene1(EventScene *scene);
void BeginAreaTransitionScene(EventScene *scene);
void FinishDoorScene6(EventScene *scene);

/* 0x800F4B58 in DAT/ST08T.BIN */
EventSceneStepFunc g_doorScene1Steps[] = {
    StartDoorScene1,
    RunEventSceneTimeline,
    FinishDoorScene1,
};

/* 0x800FFE80 in DAT/ST1902T.BIN */
EventSceneStepFunc g_eventScene8Steps[] = {
    StartEventScene8,
    AdvanceEventScene8,
    FinishEventAfterAreaChange,
};

/* 0x801013EC in DAT/ST0FT.BIN */
EventSceneStepFunc g_doorScene6Steps[] = {
    BeginAreaTransitionScene,
    RunEventSceneTimeline,
    FinishDoorScene6,
};
