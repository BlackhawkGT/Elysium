#include "auto_nav.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FEC54 */
AutoNavMarker g_ninoShipDockAutoNavExits[32] = {
    { 0x79ED0017, 0, 0 },
    { 0xF6E50119, 528, 304 },
    { 0x8E50119, 448, 0 },
    { 0xE200011B, 0, 0 },
    { 281, 0, 0 },
    { 0xE5000119, -80, -704 },
    { 539, 704, -384 },
    { 77, -384, 680 },
    { 0xE50C011B, -448, 0 },
    { 24, -800, 128 },
    { 25, -512, 880 },
    { 25, -1664, 1824 },
    { 25, 1600, -1424 },
    { 260, -1472, -768 },
    { 25, -2448, 3168 },
    { 536, -512, 128 },
    { 21, 2016, 400 },
    { 22, -2016, -1424 },
    { 23, -624, -2016 },
    { 536, 768, 1928 },
    { 281, -768, 1928 },
    { 25, -768, 1444 },
    { 26, 1472, 272 },
    { 282, -1600, -720 },
    { 27, -1600, 720 },
    { 283, 80, 1472 },
    { 795, -720, -1600 },
    { 1051, 720, -1600 },
    { 53, 0, 0 },
    { 281, -832, -80 },
    { 281, 96, 448 },
    { 281, -224, 448 },
};

/* 0x800FED54 */
uint32_t g_ninoShipDockAutoNavAreas[18] = {
    0x1000104, 0x101001B, 0x102011A, 0x103004D, 0x1040035, 0x305011B, 0x108021B, 0x2090218, 0x10B1015,
    0x10C1016, 0x20D1017, 0x10F1018, 0x5101019, 0x8151119, 0x11D101A, 0x11E131B, 0x11F141B, 0x7B8FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ship_dock_2_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAutoNavAreas, sizeof(g_ninoShipDockAutoNavAreas)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAutoNavExits, sizeof(g_ninoShipDockAutoNavExits)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAutoNavAreas, sizeof(g_ninoShipDockAutoNavAreas)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAutoNavExits, sizeof(g_ninoShipDockAutoNavExits)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAutoNavAreas, sizeof(g_ninoShipDockAutoNavAreas)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAutoNavExits, sizeof(g_ninoShipDockAutoNavExits)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAutoNavAreas, sizeof(g_ninoShipDockAutoNavAreas)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAutoNavExits, sizeof(g_ninoShipDockAutoNavExits)},
    {0},
};
