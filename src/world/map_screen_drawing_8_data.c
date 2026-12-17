#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FB994 in DAT/ST26T.BIN */
uint8_t g_saulKadaRuinsRoomFloors[32] = {
    0, 0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_8_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsRoomFloors, sizeof(g_saulKadaRuinsRoomFloors)},
    {0},
};
