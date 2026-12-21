#include "scalar_types.h"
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
