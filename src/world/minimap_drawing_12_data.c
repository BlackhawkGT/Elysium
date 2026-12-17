#include "scalar_types.h"

extern uint16_t g_commonMapRoomCells0[];
extern uint16_t g_commonMapRoomCells1[];
extern uint16_t g_commonMapRoomCells2[];

/* 0x800F083C in DAT/ST4AT.BIN, ST4DT.BIN, ST50T.BIN and ST55T.BIN */
uint16_t *g_commonMapRoomCells[3] = {
    g_commonMapRoomCells0,
    g_commonMapRoomCells1,
    g_commonMapRoomCells2,
};

/* 0x800F0834 in DAT/ST4AT.BIN */
uint16_t g_commonMapFirstCells[4] = {
    514,
    535,
    706,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_12_data[] = {
    {"DAT/ST4AT.BIN", (void *)&g_commonMapFirstCells, sizeof(g_commonMapFirstCells)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRoomCells, sizeof(g_commonMapRoomCells)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapFirstCells, sizeof(g_commonMapFirstCells)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRoomCells, sizeof(g_commonMapRoomCells)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapFirstCells, sizeof(g_commonMapFirstCells)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRoomCells, sizeof(g_commonMapRoomCells)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapFirstCells, sizeof(g_commonMapFirstCells)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRoomCells, sizeof(g_commonMapRoomCells)},
    {0},
};
