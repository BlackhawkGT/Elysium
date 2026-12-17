#include "stage_data.h"
#include "stage_spawner_data.h"

/* 0x801079B0 */
ShipDockPoint g_ninoShipDockTargetSpot[10] = {
    { -2464, 3040 }, { 2176, -2688 }, { 1152, 2560 },  { -1280, 2560 },  { -2048, -768 },
    { -2560, -768 }, { 0, -2560 },    { -2432, 1280 }, { -2432, -2304 }, { -3072, -2304 },
};

/* 0x801079D8 */
ShipDockRoutePoint g_ninoShipDockRoute0[5] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0x40, 0, 0 },
    /* 4 */ { 0, 0, 2, 0 },
};

/* 0x801079EC */
ShipDockRoutePoint g_ninoShipDockRoute1[5] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 1, 0x40, 0, 0 },
    /* 3 */ { 6, 0xC0, 0, 0 },
    /* 4 */ { 6, 0xC0, 2, 0 },
};

/* 0x80107A00 */
ShipDockRoutePoint g_ninoShipDockRoute2[2] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 0, 0, 2, 0 },
};

/* 0x80107A08 */
ShipDockRoutePoint g_ninoShipDockRoute3[2] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 0, 0, 2, 0 },
};

/* 0x80107A10 */
ShipDockRoutePoint g_ninoShipDockRoute4[6] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0x40, 0, 0 },
    /* 4 */ { 8, 0x40, 0, 0 },
    /* 5 */ { 9, 0, 1, 0 },
};

/* 0x80107A28 */
ShipDockRoutePoint g_ninoShipDockRoute6[3] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 8, 0x40, 0, 0 },
    /* 2 */ { 9, 0, 1, 0 },
};

/* 0x80107A34 */
ShipDockRoutePoint g_ninoShipDockRoute7[3] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 8, 0x40, 0, 0 },
    /* 2 */ { 9, 0, 1, 0 },
};

/* 0x80107A40 */
ShipDockRoutePoint g_ninoShipDockRoute8[4] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0, 1, 0 },
};

/* 0x80107A50 */
ShipDockRoutePoint g_ninoShipDockRoute9[4] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 1, 0x40, 0, 0 },
    /* 3 */ { 6, 0xC0, 1, 0 },
};

/* 0x80107A60 */
ShipDockRoutePoint g_ninoShipDockRoute10[2] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 0, 0, 1, 0 },
};

/* 0x80107A68 */
ShipDockRoutePoint g_ninoShipDockRoute11[2] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 0, 0, 1, 0 },
};

/* 0x80107A70 */
ShipDockRoutePoint *g_ninoShipDockRoutes[16] = {
    g_ninoShipDockRoute0, g_ninoShipDockRoute1, g_ninoShipDockRoute2,  g_ninoShipDockRoute3,
    g_ninoShipDockRoute4, g_ninoShipDockRoute1, g_ninoShipDockRoute6,  g_ninoShipDockRoute7,
    g_ninoShipDockRoute8, g_ninoShipDockRoute9, g_ninoShipDockRoute10, g_ninoShipDockRoute11,
    g_ninoShipDockRoute4, g_ninoShipDockRoute1, g_ninoShipDockRoute6,  g_ninoShipDockRoute7,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ship_dock_spawner_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute0, sizeof(g_ninoShipDockRoute0)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute1, sizeof(g_ninoShipDockRoute1)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute10, sizeof(g_ninoShipDockRoute10)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute11, sizeof(g_ninoShipDockRoute11)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute2, sizeof(g_ninoShipDockRoute2)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute3, sizeof(g_ninoShipDockRoute3)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute4, sizeof(g_ninoShipDockRoute4)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute6, sizeof(g_ninoShipDockRoute6)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute7, sizeof(g_ninoShipDockRoute7)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute8, sizeof(g_ninoShipDockRoute8)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoute9, sizeof(g_ninoShipDockRoute9)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRoutes, sizeof(g_ninoShipDockRoutes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockTargetSpot, sizeof(g_ninoShipDockTargetSpot)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute0, sizeof(g_ninoShipDockRoute0)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute1, sizeof(g_ninoShipDockRoute1)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute10, sizeof(g_ninoShipDockRoute10)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute11, sizeof(g_ninoShipDockRoute11)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute2, sizeof(g_ninoShipDockRoute2)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute3, sizeof(g_ninoShipDockRoute3)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute4, sizeof(g_ninoShipDockRoute4)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute6, sizeof(g_ninoShipDockRoute6)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute7, sizeof(g_ninoShipDockRoute7)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute8, sizeof(g_ninoShipDockRoute8)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoute9, sizeof(g_ninoShipDockRoute9)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRoutes, sizeof(g_ninoShipDockRoutes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockTargetSpot, sizeof(g_ninoShipDockTargetSpot)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute0, sizeof(g_ninoShipDockRoute0)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute1, sizeof(g_ninoShipDockRoute1)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute10, sizeof(g_ninoShipDockRoute10)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute11, sizeof(g_ninoShipDockRoute11)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute2, sizeof(g_ninoShipDockRoute2)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute3, sizeof(g_ninoShipDockRoute3)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute4, sizeof(g_ninoShipDockRoute4)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute6, sizeof(g_ninoShipDockRoute6)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute7, sizeof(g_ninoShipDockRoute7)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute8, sizeof(g_ninoShipDockRoute8)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoute9, sizeof(g_ninoShipDockRoute9)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRoutes, sizeof(g_ninoShipDockRoutes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockTargetSpot, sizeof(g_ninoShipDockTargetSpot)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute0, sizeof(g_ninoShipDockRoute0)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute1, sizeof(g_ninoShipDockRoute1)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute10, sizeof(g_ninoShipDockRoute10)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute11, sizeof(g_ninoShipDockRoute11)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute2, sizeof(g_ninoShipDockRoute2)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute3, sizeof(g_ninoShipDockRoute3)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute4, sizeof(g_ninoShipDockRoute4)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute6, sizeof(g_ninoShipDockRoute6)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute7, sizeof(g_ninoShipDockRoute7)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute8, sizeof(g_ninoShipDockRoute8)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoute9, sizeof(g_ninoShipDockRoute9)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRoutes, sizeof(g_ninoShipDockRoutes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockTargetSpot, sizeof(g_ninoShipDockTargetSpot)},
    {0},
};
