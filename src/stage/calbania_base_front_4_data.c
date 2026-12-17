#include "auto_nav.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100FE8 */
AutoNavMarker g_calbaniaBaseFrontAutoNavExits[16] = {
    { 0xB6B30023, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 34, -4864, -1792 },       { 48, 6400, -576 },
    { 32, 354, 8000 },    { 32, 3840, -5376 },  { 34, -3840, 4352 },        { 31, 9984, 14592 },
    { 33, 14080, 768 },   { 79, -10496, 9776 }, { 260, 208, 4864 },         { 32, -3328, 5376 },
};

/* 0x80101068 */
AutoNavMarker g_calbaniaBaseFrontLateAutoNavExits[16] = {
    { 0x4A84001F, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 260, 208, -2304 },        { 34, -4864, -1792 },
    { 48, 6400, -576 },   { 32, 354, 8000 },    { 32, 3840, -5376 },        { 34, -3840, 4352 },
    { 31, 9984, 14592 },  { 33, 14080, 768 },   { 79, -10496, 9776 },       { 32, -3328, 5376 },
};

/* 0x801010E8 */
uint32_t g_calbaniaBaseFrontAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1050030, 0x206101F, 0x1081120, 0x2091021, 0x30B1022, 0x20E1023, 0x7D0FFFF,
};

/* 0x80101110 */
uint32_t g_calbaniaBaseFrontLateAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1051030, 0x306101F, 0x1091120, 0x20A1021, 0x30C1022, 0x10F1023, 0x7D0FFFF,
};

/* 0x80101138 - map cells, x in the high byte and z in the low byte */
uint16_t g_calbaniaBaseFrontStory9Cells[14] = {
    0x4F3F, 0x4D3E, 0x4B3E, 0x4A3E, 0x483E, 0x463E, 0x473D, 0x473B, 0x463A, 0x4738, 0x4637, 0x4735, 0x4633, 0x4632,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calbania_base_front_4_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontAutoNavAreas, sizeof(g_calbaniaBaseFrontAutoNavAreas)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontAutoNavExits, sizeof(g_calbaniaBaseFrontAutoNavExits)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavAreas, sizeof(g_calbaniaBaseFrontLateAutoNavAreas)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavExits, sizeof(g_calbaniaBaseFrontLateAutoNavExits)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaBaseFrontStory9Cells, sizeof(g_calbaniaBaseFrontStory9Cells)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontAutoNavAreas, sizeof(g_calbaniaBaseFrontAutoNavAreas)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontAutoNavExits, sizeof(g_calbaniaBaseFrontAutoNavExits)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavAreas, sizeof(g_calbaniaBaseFrontLateAutoNavAreas)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavExits, sizeof(g_calbaniaBaseFrontLateAutoNavExits)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaBaseFrontStory9Cells, sizeof(g_calbaniaBaseFrontStory9Cells)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontAutoNavAreas, sizeof(g_calbaniaBaseFrontAutoNavAreas)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontAutoNavExits, sizeof(g_calbaniaBaseFrontAutoNavExits)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavAreas, sizeof(g_calbaniaBaseFrontLateAutoNavAreas)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontLateAutoNavExits, sizeof(g_calbaniaBaseFrontLateAutoNavExits)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaBaseFrontStory9Cells, sizeof(g_calbaniaBaseFrontStory9Cells)},
    {0},
};
