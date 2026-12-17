#include "cell_area.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F67A4 in DAT/ST3302T.BIN */
CellArea g_wojigaironStompTowardPlayerReleasingOrbsAlertCells[9] = {
    { -5, -6, 10, 10 }, { -9, -10, 4, 4 }, { -5, -10, 10, 4 }, { 5, -10, 4, 4 }, { -9, -6, 4, 10 },
    { 5, -6, 4, 10 },   { -9, 4, 4, 4 },   { -5, 4, 10, 4 },   { 5, 4, 4, 4 },
};

/* 0x800F67C8 in DAT/ST3302T.BIN */
CellArea g_wojigaironStompTowardPlayerReleasingOrbsArenaCells[10] = {
    { -6, -7, 12, 12 }, { 0, -8, 0, -11 }, { 0, -2, 0, -11 }, { 0, 8, 0, -11 }, { 0, -8, 0, 4 },
    { 0, -8, 0, 2 },    { 0, -8, 0, 6 },   { 0, 0, 0, 6 },    { 0, 8, 0, 6 },   { 0, 8, 0, -2 },
};

/* 0x800F67F0 in DAT/ST3302T.BIN */
uint8_t g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_5_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsAlertCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsArenaCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsArenaCells)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsStatsRows, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsAlertCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsArenaCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsArenaCells)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsStatsRows, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsAlertCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsArenaCells, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsArenaCells)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStompTowardPlayerReleasingOrbsStatsRows, sizeof(g_wojigaironStompTowardPlayerReleasingOrbsStatsRows)},
    {0},
};
