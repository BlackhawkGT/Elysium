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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_5_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST08T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST08T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST08T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST08T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST09T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST0CT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST2901T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST29T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST2AT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST2BT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST2CT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST3BT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST3C01T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST3CT.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1CameraScript, sizeof(g_doorScene1CameraScript)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1CameraViews, sizeof(g_doorScene1CameraViews)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1Directions, sizeof(g_doorScene1Directions)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1DoorMotions, sizeof(g_doorScene1DoorMotions)},
    {"DAT/ST47T.BIN", (void *)&g_doorScene1Timeline, sizeof(g_doorScene1Timeline)},
    {0},
};
