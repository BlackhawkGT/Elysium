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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_state_runners_3_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST0FT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST12T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST13T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST14T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST1902T.BIN", (void *)&g_eventScene8Steps, sizeof(g_eventScene8Steps)},
    {"DAT/ST19T.BIN", (void *)&g_eventScene8Steps, sizeof(g_eventScene8Steps)},
    {"DAT/ST26T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST27T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST28T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST2DT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene8Steps, sizeof(g_eventScene8Steps)},
    {"DAT/ST2ET.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene8Steps, sizeof(g_eventScene8Steps)},
    {"DAT/ST2FT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST3001T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST30T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST31T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST33T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST34T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST3501T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST35T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST36T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST37T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST38T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST41T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST42T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST43T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST44T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST45T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1Steps, sizeof(g_doorScene1Steps)},
    {"DAT/ST4AT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST4CT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST4DT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST4ET.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST4FT.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST50T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST51T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST55T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {"DAT/ST58T.BIN", (void *)&g_doorScene6Steps, sizeof(g_doorScene6Steps)},
    {0},
};
