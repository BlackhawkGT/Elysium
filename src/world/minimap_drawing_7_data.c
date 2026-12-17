#include "map_rooms.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FB870 in DAT/ST26T.BIN */
uint16_t g_saulKadaRuinsRoomVisitStarts[30] = {
    104, 108, 122, 124, 127, 129, 145, 146, 178, 180, 182, 188, 190, 192, 196,
    198, 205, 248, 250, 251, 261, 265, 268, 282, 283, 288, 292, 294, 297, 0,
};

/* 0x800FB8AC in DAT/ST26T.BIN */
MapScreenRoom g_saulKadaRuinsMapRooms[29] = {
    { 60, 54, 3, 9, -136, 160 },  { 47, 56, 16, 7, 0, 176 },     { 60, 58, 3, 5, 104, 176 },
    { 60, 57, 3, 6, 120, 248 },   { 60, 60, 3, 3, 120, 304 },    { 45, 56, 18, 7, -16, 176 },
    { 58, 62, 5, 1, -120, 224 },  { 47, 47, 16, 16, -16, 40 },   { 60, 60, 3, 3, -88, 112 },
    { 56, 61, 7, 2, 120, 280 },   { 56, 57, 7, 6, 216, 264 },    { 60, 58, 3, 5, 216, 192 },
    { 59, 59, 4, 4, 288, 280 },   { 58, 57, 5, 6, 312, 344 },    { 60, 60, 3, 3, 312, 400 },
    { 56, 55, 7, 8, 136, 344 },   { 44, 45, 19, 18, -152, -40 }, { 60, 60, 3, 3, -56, -192 },
    { 62, 58, 1, 5, -232, -192 }, { 55, 53, 8, 10, -240, -296 }, { 59, 55, 4, 8, -304, -344 },
    { 57, 59, 6, 4, -240, -392 }, { 52, 53, 11, 10, -8, 232 },   { 58, 62, 5, 1, -120, 272 },
    { 56, 58, 7, 5, -200, 272 },  { 58, 58, 5, 5, -280, 272 },   { 60, 60, 3, 3, -280, 320 },
    { 59, 58, 4, 5, -320, 208 },  { 60, 60, 3, 3, -328, 160 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_7_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsMapRooms, sizeof(g_saulKadaRuinsMapRooms)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsRoomVisitStarts, sizeof(g_saulKadaRuinsRoomVisitStarts)},
    {0},
};
