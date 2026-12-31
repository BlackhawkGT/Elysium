#include "door_scenes.h"
#include "event_scene_8.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "scene_camera_data.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "state_tables.h"

void ReleaseSwingingDoor(EventScene *scene);
void WalkPlayerSlowlyThroughDoor(struct EventScene *scene);
void StartPlayerAnimation53AtCue(EventScene *scene);
void OpenDoorAtCue(EventScene *scene);

/* 0x800F4A90 in DAT/ST08T.BIN */
EventStep g_doorScene0Timeline[5] = {
    EVENT_STEP(0, 0, 9, StartPlayerAnimation53AtCue),
    EVENT_STEP(0, 1, 17, OpenDoorAtCue),
    EVENT_STEP(0, 2, 17, ReleaseSwingingDoor),
    EVENT_STEP(0, 3, 30, WalkPlayerSlowlyThroughDoor),
    EVENT_END,
};

/* 0x800F3B3C in DAT/ST04T.BIN */
uintptr_t g_doorScene0CameraScript[1] = {
    SCENE_END,
};

/* 0x800F3B68 in DAT/ST04T.BIN */
PaddedShortVector g_doorScene0CameraViews[8] = {
    { 80, 1784, 800, 0 },  { 104, -1351, 736, 0 }, { 160, 1760, 800, 0 }, { 128, 1880, 496, 0 },
    { 160, 1424, 664, 0 }, { 176, -2520, 776, 0 }, { 88, 1864, 856, 0 },  { 88, -2608, 760, 0 },
};

/* 0x800F3BBC in DAT/ST04T.BIN */
EventStep g_eventScene4Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

/* 0x800F4B84 in DAT/ST08T.BIN */
uintptr_t g_stopPlayerSceneCameraScript[1] = {
    SCENE_END,
};

/* 0x800F4B98 in DAT/ST08T.BIN */
PaddedShortVector g_stopPlayerSceneCameraViews[5] = {
    { 280, 3472, 1216, 0 }, { 64, 144, 904, 0 }, { 112, 2186, 2320, 0 }, { -40, 632, 712, 0 }, { 80, 2186, 1883, 0 },
};

/* 0x801013CC in DAT/ST0FT.BIN */
PaddedShortVector g_relativeCameraViews[3] = {
    { 0, 2048, 768, 0 },
    { 160, 1760, 800, 0 },
    { 208, 2048, 800, 0 },
};

/* 0x80101388 in DAT/ST0FT.BIN */
uintptr_t g_areaDoorSceneCameraScript[1] = {
    SCENE_END,
};

/* 0x801013F8 in DAT/ST0FT.BIN */
AreaTransitionDoorMotion g_areaTransitionDoorMotions[3] = {
    { 128, 0 },
    { 160, 0 },
    { 256, 0 },
};

/* 0x800F3BCC in DAT/ST04T.BIN */
uintptr_t g_eventScene9CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800F3BD4 in DAT/ST04T.BIN */
EventStep g_eventScene9Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

void WalkPlayerThroughDoor(EventScene *scene);

/* 0x800F4B10 in DAT/ST08T.BIN */
EventStep g_doorScene1Timeline[5] = {
    EVENT_STEP(0, 0, 9, StartPlayerAnimation53AtCue),
    EVENT_STEP(0, 1, 17, OpenDoorAtCue),
    EVENT_STEP(0, 2, 17, ReleaseSwingingDoor),
    EVENT_STEP(0, 3, 30, WalkPlayerThroughDoor),
    EVENT_END,
};

/* 0x800F4B0C in DAT/ST08T.BIN */
uintptr_t g_doorScene1CameraScript[1] = {
    SCENE_END,
};

/* 0x800F4B38 in DAT/ST08T.BIN */
PaddedShortVector g_doorScene1CameraViews[4] = {
    { 0, 2048, 768, 0 },
    { 400, 2232, 1000, 0 },
    { 96, 1784, 992, 0 },
    { 208, 2048, 800, 0 },
};

/* 0x800F4B64 in DAT/ST08T.BIN */
signed char g_doorScene1Directions[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

/* 0x800F4B6C in DAT/ST08T.BIN */
AreaTransitionDoorMotion g_doorScene1DoorMotions[2] = {
    { 160, 64 },
    { 192, 64 },
};

/* 0x80107E58 in DAT/ST1802T.BIN */
uintptr_t g_doorScene2CameraScript[1] = {
    SCENE_END,
};

/* 0x80107E7C in DAT/ST1802T.BIN */
PaddedShortVector g_doorScene2CameraViews[3] = {
    { 0, 2048, 768, 0 },
    { 160, 1760, 800, 0 },
    { 208, 2048, 800, 0 },
};

/* 0x80107EA0 in DAT/ST1802T.BIN */
signed char g_doorScene2Directions[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

/* 0x80107EA8 in DAT/ST1802T.BIN */
AreaTransitionDoorMotion g_doorScene2DoorMotions[2] = {
    { 128, 0 },
    { 160, 0 },
};

/* 0x800FE594 */
uintptr_t g_eventScene11CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800FE59C */
EventStep g_eventScene11Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

void StartDoorScene0(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishDoorScene0(EventScene *scene);

/* 0x800EFBEC in DAT/ST1AT.BIN (US 0x800EFEF8) */
EventSceneStepFunc g_doorScene0Steps[3] = {
    StartDoorScene0,
    RunEventSceneTimeline,
    FinishDoorScene0,
};

/* 0x800F4BCC in DAT/ST08T.BIN; 23 other stage files have a copy. */
signed char g_eventSceneStartDirections[5] = { -1, 0, 1, 0, -1 };

void StartDoorScene2(EventScene *scene);
void FinishDoorScene2(EventScene *scene);
void FinishEventAfterAreaChange(EventScene *scene);
void StartDoorScene1(EventScene *scene);
void FinishDoorScene1(EventScene *scene);
void BeginAreaTransitionScene(EventScene *scene);
void FinishDoorScene6(EventScene *scene);

/* 0x800EFC3C in DAT/ST1AT.BIN (US 0x800EFF48) */
EventSceneStepFunc g_doorScene2Steps[3] = {
    StartDoorScene2,
    RunEventSceneTimeline,
    FinishDoorScene2,
};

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
