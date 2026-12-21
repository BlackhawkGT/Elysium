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
