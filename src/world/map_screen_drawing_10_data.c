#include "map_rooms.h"

/* 0x800F8F48 in DAT/ST55T.BIN */
MapScreenRoom g_commonMapRooms0[7] = {
    /* 0 */ { 58, 59, 5, 4, -104, -40 },
    /* 1 */ { 56, 58, 7, 5, -56, 16 },
    /* 2 */ { 59, 60, 4, 3, 16, 48 },
    /* 3 */ { 57, 58, 6, 5, 80, 16 },
    /* 4 */ { 59, 59, 4, 4, 112, -40 },
    /* 5 */ { 58, 60, 5, 3, 56, -48 },
    /* 6 */ { 56, 60, 7, 3, -24, -48 },
};

/* 0x800F8F80 in DAT/ST55T.BIN */
uint16_t g_commonMapRoomCells1[10] = {
    535, 537, 541, 543, 547, 551, 554, 559, 566, 0,
};

/* 0x800F8F94 in DAT/ST55T.BIN */
MapScreenRoom g_commonMapRooms1[9] = {
    /* 0 */ { 60, 60, 3, 3, -32, 120 },
    /* 1 */ { 58, 58, 5, 5, -32, 72 },
    /* 2 */ { 58, 60, 5, 3, -96, 56 },
    /* 3 */ { 59, 55, 4, 8, -136, 0 },
    /* 4 */ { 58, 57, 5, 6, -80, -96 },
    /* 5 */ { 56, 60, 7, 3, 0, -56 },
    /* 6 */ { 57, 57, 6, 6, 88, -48 },
    /* 7 */ { 56, 56, 7, 7, 112, 40 },
    /* 8 */ { 58, 60, 5, 3, 32, 72 },
};

/* 0x800F8FF4 in DAT/ST55T.BIN */
MapScreenRoom g_commonMapRooms2[11] = {
    /* 0 */ { 56, 55, 7, 8, 56, 168 },
    /* 1 */ { 56, 62, 7, 1, -40, 160 },
    /* 2 */ { 56, 60, 7, 3, -136, 160 },
    /* 3 */ { 57, 52, 6, 11, -16, 32 },
    /* 4 */ { 60, 60, 3, 3, -72, -16 },
    /* 5 */ { 53, 56, 10, 7, 64, 32 },
    /* 6 */ { 60, 60, 3, 3, 152, 64 },
    /* 7 */ { 55, 58, 8, 5, 80, -48 },
    /* 8 */ { 59, 59, 4, 4, 160, -40 },
    /* 9 */ { 58, 56, 5, 7, 40, -128 },
    /* 10 */ { 60, 59, 3, 4, 40, -200 },
};

/* 0x800F9060 in DAT/ST55T.BIN */
/* 0x800F0848 in DAT/ST4AT.BIN */
MapScreenRoom *g_commonMapRooms[3] = {
    g_commonMapRooms0,
    g_commonMapRooms1,
    g_commonMapRooms2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_10_data[] = {
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRoomCells1, sizeof(g_commonMapRoomCells1)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRooms, sizeof(g_commonMapRooms)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRooms0, sizeof(g_commonMapRooms0)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRooms1, sizeof(g_commonMapRooms1)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRooms2, sizeof(g_commonMapRooms2)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRoomCells1, sizeof(g_commonMapRoomCells1)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRooms, sizeof(g_commonMapRooms)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRooms0, sizeof(g_commonMapRooms0)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRooms1, sizeof(g_commonMapRooms1)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRooms2, sizeof(g_commonMapRooms2)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRoomCells1, sizeof(g_commonMapRoomCells1)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRooms, sizeof(g_commonMapRooms)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRooms0, sizeof(g_commonMapRooms0)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRooms1, sizeof(g_commonMapRooms1)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRooms2, sizeof(g_commonMapRooms2)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRoomCells1, sizeof(g_commonMapRoomCells1)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRooms, sizeof(g_commonMapRooms)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRooms0, sizeof(g_commonMapRooms0)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRooms1, sizeof(g_commonMapRooms1)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRooms2, sizeof(g_commonMapRooms2)},
    {0},
};
