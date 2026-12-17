#include "map_rooms.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80101960 in DAT/ST41T.BIN */
uint16_t g_defenseAreaRoomCells[32] = {
    935,  942,  944,  950,  956,  958,  963,  975,  982,  984,  987,  988,  990,  995,  997,  999,
    1000, 1005, 1010, 1013, 1016, 1018, 1030, 1034, 1037, 1038, 1043, 1045, 1047, 1068, 1071, 0,
};

/* 0x801019A0 in DAT/ST41T.BIN */
MapScreenRoom g_defenseAreaMapRooms[31] = {
    { 57, 54, 6, 9, 56, -200 },  { 60, 58, 3, 5, 16, -104 },   { 56, 57, 7, 6, -32, -32 },
    { 56, 57, 7, 6, -80, 48 },   { 60, 60, 3, 3, -16, 56 },    { 57, 57, 6, 6, -168, 64 },
    { 47, 57, 16, 6, -56, 144 }, { 56, 56, 7, 7, 112, 168 },   { 58, 60, 5, 3, 80, 232 },
    { 56, 60, 7, 3, 0, 248 },    { 58, 62, 5, 1, -80, 248 },   { 60, 60, 3, 3, -128, 248 },
    { 56, 58, 7, 5, 208, 168 },  { 60, 60, 3, 3, 272, 168 },   { 62, 51, 1, 12, 128, 32 },
    { 62, 57, 1, 6, 128, -16 },  { 58, 56, 5, 7, 128, 72 },    { 57, 57, 6, 6, 104, 160 },
    { 58, 59, 5, 4, 32, 160 },   { 55, 60, 8, 3, -56, 168 },   { 60, 60, 3, 3, -128, 168 },
    { 54, 53, 9, 10, -32, 64 },  { 58, 58, 5, 5, -16, 88 },    { 58, 59, 5, 4, -128, 0 },
    { 62, 59, 1, 4, -128, -48 }, { 57, 57, 6, 6, -120, -112 }, { 58, 60, 5, 3, -48, -120 },
    { 60, 60, 3, 3, 0, -120 },   { 54, 45, 9, 18, -224, 128 }, { 55, 60, 8, 3, -216, 72 },
    { 60, 60, 3, 3, -144, 72 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_16_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaMapRooms, sizeof(g_defenseAreaMapRooms)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoomCells, sizeof(g_defenseAreaRoomCells)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaMapRooms, sizeof(g_defenseAreaMapRooms)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoomCells, sizeof(g_defenseAreaRoomCells)},
    {0},
};
