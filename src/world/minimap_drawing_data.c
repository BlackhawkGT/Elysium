#include "scalar_types.h"
#include "state_tables.h"

/* 0x80108F94 in DAT/ST1F01T.BIN */
uint32_t g_calbaniaIslandMinimapPages[4] = {
    25,
    24,
    24,
    25,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST20T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST21T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST22T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST23T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaIslandMinimapPages, sizeof(g_calbaniaIslandMinimapPages)},
    {0},
};
