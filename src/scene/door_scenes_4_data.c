#include "scalar_types.h"
#include "scene_script.h"
#include "state_tables.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_4_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST04T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST06T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST06T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST07T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST07T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1001T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1001T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST10T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST10T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1802T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1802T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1804T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST18T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1F01T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1F01T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1F02T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1F02T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST1FT.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST1FT.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST23T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST23T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST24T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST24T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {"DAT/ST48T.BIN", (void *)&g_eventScene9CameraScript, sizeof(g_eventScene9CameraScript)},
    {"DAT/ST48T.BIN", (void *)&g_eventScene9Timeline, sizeof(g_eventScene9Timeline)},
    {0},
};
