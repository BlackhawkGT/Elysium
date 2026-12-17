#include "map_rooms.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F4E70 in DAT/ST08T.BIN */
MapScreenRoom g_outdoorMinimapRooms[22] = {
    { 0, 0, 0, 0, 96, 142 },  { 0, 0, 0, 0, 108, 108 }, { 0, 0, 0, 0, 93, 113 },  { 0, 0, 0, 0, 160, 112 },
    { 0, 0, 0, 0, 91, 119 },  { 0, 0, 0, 0, 73, 183 },  { 0, 0, 0, 0, 160, 182 }, { 0, 0, 0, 0, 110, 130 },
    { 0, 0, 0, 0, 99, 127 },  { 0, 0, 0, 0, 106, 137 }, { 0, 0, 0, 0, 106, 137 }, { 0, 0, 0, 0, 108, 140 },
    { 0, 0, 0, 0, 120, 134 }, { 0, 0, 0, 0, 38, 144 },  { 0, 0, 0, 0, 110, 125 }, { 0, 0, 0, 0, 128, 170 },
    { 0, 0, 0, 0, 100, 61 },  { 0, 0, 0, 0, 42, 110 },  { 0, 0, 0, 0, 163, 150 }, { 0, 0, 0, 0, 100, 138 },
    { 0, 0, 0, 0, 103, 93 },  { 0, 0, 0, 0, 84, 203 },
};

/* 0x800F4F20 in DAT/ST08T.BIN */
uint32_t g_outdoorMinimapCluts[22] = {
    0x1D7DC0, 0xC7DC0,  0x1D7DC0, 0xC7DC0,  0xC7DC0,  0xC7DC0,  0xC7DC0,  0xC7DC0,  0x97FC8,  0x1C7DC0, 0x1D7DC1,
    0x1C7DC0, 0x1D7DC1, 0x1C7DC0, 0x1C7DC0, 0x1C7DC0, 0x1C7DC0, 0x1B7DC0, 0x1B7DC0, 0x1C7DC1, 0x1D7DC2, 0x1D7DC2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_6_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST08T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST09T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST09T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST0BT.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST0BT.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST20T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST20T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST2901T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST2901T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST29T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST29T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST2AT.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST2AT.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST2BT.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST2BT.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST3001T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST3001T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST30T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST30T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST31T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST31T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST3BT.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST3BT.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST3C01T.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST3C01T.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {"DAT/ST3CT.BIN", (void *)&g_outdoorMinimapCluts, sizeof(g_outdoorMinimapCluts)},
    {"DAT/ST3CT.BIN", (void *)&g_outdoorMinimapRooms, sizeof(g_outdoorMinimapRooms)},
    {0},
};
