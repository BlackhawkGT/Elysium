#include "auto_nav.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0A0C in DAT/ST21T.BIN */
AutoNavMarker g_calbaniaPlainsAEarlyAutoNavExits[16] = {
    { 0xB6B30023, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 34, -4864, -1792 },       { 48, 6400, -576 },
    { 32, 354, 8000 },    { 32, 3840, -5376 },  { 34, -3840, 4352 },        { 31, 9984, 14592 },
    { 33, 14080, 768 },   { 79, -10496, 9776 }, { 260, 208, 4864 },         { 32, -3328, 5376 },
};

/* 0x800F0A8C in DAT/ST21T.BIN */
AutoNavMarker g_calbaniaPlainsALateAutoNavExits[16] = {
    { 0x4A84001F, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 260, 208, -2304 },        { 34, -4864, -1792 },
    { 48, 6400, -576 },   { 32, 354, 8000 },    { 32, 3840, -5376 },        { 34, -3840, 4352 },
    { 31, 9984, 14592 },  { 33, 14080, 768 },   { 79, -10496, 9776 },       { 32, -3328, 5376 },
};

/* 0x800F0B0C in DAT/ST21T.BIN */
uint32_t g_calbaniaPlainsAEarlyAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1050030, 0x206101F, 0x1081120, 0x2091021, 0x30B1022, 0x20E1023, 0x7D0FFFF,
};

/* 0x800F0B34 in DAT/ST21T.BIN */
uint32_t g_calbaniaPlainsALateAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1051030, 0x306101F, 0x1091120, 0x20A1021, 0x30C1022, 0x10F1023, 0x7D0FFFF,
};

/* 0x800FE190 */
signed char g_calincaRuinsAAreaCountingGroups[10][4] = {
    { -1, -1, -1, -1 }, { 0, -1, -1, -1 }, { 5, 5, 5, 5 },   { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
    { 6, 6, 6, 6 },     { 4, 1, 1, -1 },   { -1, 3, 3, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
};

/* 0x801032D4 */
signed char g_calincaRuinsBAreaCountingGroups[12][2] = {
    { -1, -1 }, { 2, 2 },   { 3, 3 }, { -1, -1 }, { 1, -1 },  { -1, -1 },
    { 4, 4 },   { 11, 11 }, { 5, 5 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calbania_plains_and_calinca_ruins_areas_data[] = {
    {"DAT/ST21T.BIN", (void *)&g_calbaniaPlainsAEarlyAutoNavAreas, sizeof(g_calbaniaPlainsAEarlyAutoNavAreas)},
    {"DAT/ST21T.BIN", (void *)&g_calbaniaPlainsAEarlyAutoNavExits, sizeof(g_calbaniaPlainsAEarlyAutoNavExits)},
    {"DAT/ST21T.BIN", (void *)&g_calbaniaPlainsALateAutoNavAreas, sizeof(g_calbaniaPlainsALateAutoNavAreas)},
    {"DAT/ST21T.BIN", (void *)&g_calbaniaPlainsALateAutoNavExits, sizeof(g_calbaniaPlainsALateAutoNavExits)},
    {"DAT/ST22T.BIN", (void *)&g_calbaniaPlainsAEarlyAutoNavAreas, sizeof(g_calbaniaPlainsAEarlyAutoNavAreas)},
    {"DAT/ST22T.BIN", (void *)&g_calbaniaPlainsAEarlyAutoNavExits, sizeof(g_calbaniaPlainsAEarlyAutoNavExits)},
    {"DAT/ST22T.BIN", (void *)&g_calbaniaPlainsALateAutoNavAreas, sizeof(g_calbaniaPlainsALateAutoNavAreas)},
    {"DAT/ST22T.BIN", (void *)&g_calbaniaPlainsALateAutoNavExits, sizeof(g_calbaniaPlainsALateAutoNavExits)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaCountingGroups, sizeof(g_calincaRuinsAAreaCountingGroups)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsBAreaCountingGroups, sizeof(g_calincaRuinsBAreaCountingGroups)},
    {0},
};
