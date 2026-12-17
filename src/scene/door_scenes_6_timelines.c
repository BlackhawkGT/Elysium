#include "door_scene_cues.h"
#include "door_scenes.h"
#include "event_timeline.h"

/* 0x800EFC04 in DAT/ST1AT.BIN (US 0x800EFF10) */
EventStep g_doorScene2Timeline[4] = {
    EVENT_STEP(0, 0, 10, OpenBothDoors),
    EVENT_STEP(0, 1, 10, StopBothDoorsAndWalkPlayer),
    EVENT_STEP(0, 2, 9, CloseBothDoors),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_6_timelines[] = {
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2Timeline, sizeof(g_doorScene2Timeline)},
    {0},
};
