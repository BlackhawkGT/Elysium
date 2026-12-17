#include "map_rooms.h"
#include "state_tables.h"

/* 0x800F4DE0 in DAT/ST08T.BIN */
MapScreenRoom g_calincaMapRooms[18] = {
    { 0, 0, 0, 0, 48, 183 }, { 0, 0, 0, 0, 116, 176 }, { 0, 0, 0, 0, 138, 176 }, { 0, 0, 1, 0, 248, 142 },
    { 0, 0, 0, 0, 19, 151 }, { 0, 0, 1, 0, 37, 134 },  { 0, 0, 0, 0, 16, 121 },  { 0, 0, 1, 0, 32, 108 },
    { 0, 0, 1, 0, 32, 106 }, { 0, 0, 1, 0, 27, 108 },  { 0, 0, 0, 0, 16, 89 },   { 0, 0, 1, 0, 34, 56 },
    { 0, 0, 1, 0, 37, 107 }, { 0, 0, 1, 0, 27, 97 },   { 0, 0, 1, 0, 41, 95 },   { 0, 0, 1, 0, 39, 101 },
    { 0, 0, 1, 0, 38, 99 },  { 0, 0, 1, 0, 41, 99 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_4_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST09T.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0AT.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0BT.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0CT.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0E01T.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {"DAT/ST47T.BIN", (void *)&g_calincaMapRooms, sizeof(g_calincaMapRooms)},
    {0},
};
