#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107EC8 */
uintptr_t g_eventScene10CameraScript[2] = {
    0,
    0xFFFFFFFF,
};

/* 0x80107ED0 */
EventStep g_eventScene10Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_shared_event_scenes_3_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_eventScene10CameraScript, sizeof(g_eventScene10CameraScript)},
    {"DAT/ST1802T.BIN", (void *)&g_eventScene10Timeline, sizeof(g_eventScene10Timeline)},
    {"DAT/ST1804T.BIN", (void *)&g_eventScene10CameraScript, sizeof(g_eventScene10CameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_eventScene10Timeline, sizeof(g_eventScene10Timeline)},
    {"DAT/ST18T.BIN", (void *)&g_eventScene10CameraScript, sizeof(g_eventScene10CameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_eventScene10Timeline, sizeof(g_eventScene10Timeline)},
    {0},
};
