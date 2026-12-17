#include "minimap_tiles.h"
#include "state_tables.h"

/* 0x800E9E48 in DAT/ST59T.BIN */
MinimapLayout g_stage59To5BMinimaps[3] = {
    { 0, 8, 40, 53 },
    { 0, 20, 44, 45 },
    { 0, 24, 46, 45 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_2_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_stage59To5BMinimaps, sizeof(g_stage59To5BMinimaps)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59To5BMinimaps, sizeof(g_stage59To5BMinimaps)},
    {"DAT/ST5BT.BIN", (void *)&g_stage59To5BMinimaps, sizeof(g_stage59To5BMinimaps)},
    {0},
};
