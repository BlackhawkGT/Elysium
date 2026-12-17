#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FEFB4 in DAT/ST2DT.BIN */
uint8_t g_calincaRuinsRoomFloors[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 3, 3, 3, 3, 3, 4, 4, 4, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_4_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoomFloors, sizeof(g_calincaRuinsRoomFloors)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoomFloors, sizeof(g_calincaRuinsRoomFloors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoomFloors, sizeof(g_calincaRuinsRoomFloors)},
    {0},
};
