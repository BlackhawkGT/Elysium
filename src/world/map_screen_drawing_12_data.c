#include "map_rooms.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F48B0 in DAT/ST43T.BIN */
uint16_t g_motherZoneRoomCells[26] = {
    1073, 1077, 1080, 1085, 1087, 1088, 1091, 1099, 1107, 1112, 1113, 1114, 1119,
    1124, 1126, 1132, 1136, 1149, 1154, 1155, 1157, 1158, 1160, 1165, 1166, 1168,
};

/* 0x800F48E4 in DAT/ST43T.BIN */
MapScreenRoom g_motherZoneMinimapRooms[26] = {
    { 58, 57, 5, 6, -40, -96 },    { 59, 58, 4, 5, -16, -24 },   { 57, 58, 7, 5, 56, 8 },
    { 59, 60, 4, 3, 128, 8 },      { 57, 62, 6, 1, 192, 8 },     { 57, 60, 6, 3, 192, -8 },
    { 56, 54, 7, 9, 152, -88 },    { 53, 57, 10, 6, 80, -144 },  { 56, 58, 7, 5, -40, -104 },
    { 59, 62, 4, 1, -112, -104 },  { 59, 62, 4, 1, -112, -104 }, { 56, 58, 7, 5, -40, -104 },
    { 56, 58, 7, 5, 56, -104 },    { 59, 60, 4, 3, 128, -104 },  { 57, 55, 6, 8, 192, -48 },
    { 58, 58, 5, 5, 200, -24 },    { 52, 54, 11, 9, 88, -88 },   { 56, 58, 7, 5, -40, -104 },
    { 59, 62, 4, 1, -112, -104 },  { 59, 60, 4, 3, -160, -104 }, { 59, 62, 4, 1, -208, -104 },
    { 53, 62, 10, 1, -160, -104 }, { 57, 57, 6, 6, -48, -96 },   { 62, 56, 1, 7, -40, -8 },
    { 60, 58, 3, 5, -40, 72 },     { 58, 57, 5, 6, -40, 144 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_12_data[] = {
    {"DAT/ST43T.BIN", (void *)&g_motherZoneMinimapRooms, sizeof(g_motherZoneMinimapRooms)},
    {"DAT/ST43T.BIN", (void *)&g_motherZoneRoomCells, sizeof(g_motherZoneRoomCells)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneMinimapRooms, sizeof(g_motherZoneMinimapRooms)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneRoomCells, sizeof(g_motherZoneRoomCells)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneMinimapRooms, sizeof(g_motherZoneMinimapRooms)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneRoomCells, sizeof(g_motherZoneRoomCells)},
    {"DAT/ST4CT.BIN", (void *)&g_motherZoneMinimapRooms, sizeof(g_motherZoneMinimapRooms)},
    {"DAT/ST4CT.BIN", (void *)&g_motherZoneRoomCells, sizeof(g_motherZoneRoomCells)},
    {"DAT/ST58T.BIN", (void *)&g_motherZoneMinimapRooms, sizeof(g_motherZoneMinimapRooms)},
    {"DAT/ST58T.BIN", (void *)&g_motherZoneRoomCells, sizeof(g_motherZoneRoomCells)},
    {0},
};
