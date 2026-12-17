#include "door_scenes.h"
#include "event_timeline.h"
#include "shared_event_scenes.h"

/* 0x800F2F30 in DAT/ST11T.BIN */
EventStep g_stopPlayerSceneTimeline[2] = {
    EVENT_STEP(0, 0, 39, MovePlayerForwardOnFloor),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_shared_event_scenes_timelines[] = {
    {"DAT/ST08T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST09T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0BT.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0DT.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0E01T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0E02T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0ET.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST0FT.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1001T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST10T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1101T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST11T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1D01T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1DT.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1F01T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1F02T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST1FT.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST21T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST22T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST23T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST24T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST2502T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST25T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {"DAT/ST48T.BIN", (void *)&g_stopPlayerSceneTimeline, sizeof(g_stopPlayerSceneTimeline)},
    {0},
};
