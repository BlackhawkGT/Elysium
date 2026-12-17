#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FDC7C */
uint16_t g_glydeCarUnusedValueA = 0;

/* 0x800FDC7E */
uint16_t g_glydeCarUnusedValueB = 0;

/* 0x800FDC80 */
uint16_t g_glydeCarDebugCounter = 0;

/* 0x800FDC82 - unused bytes */
uint16_t g_glydeCarDebugCounterPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_7_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarDebugCounterPadding, sizeof(g_glydeCarDebugCounterPadding)},
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarDebugCounterPadding, sizeof(g_glydeCarDebugCounterPadding)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarDebugCounterPadding, sizeof(g_glydeCarDebugCounterPadding)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {0},
};
