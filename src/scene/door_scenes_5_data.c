#include "scene_script.h"
#include "state_tables.h"
#include "door_scenes.h"
#include "scalar_types.h"

void ReleaseSwingingDoor(EventScene *scene);
void StartPlayerAnimation53AtCue(EventScene *scene);
void OpenDoorAtCue(EventScene *scene);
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
