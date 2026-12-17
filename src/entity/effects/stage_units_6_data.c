#include "scalar_types.h"
#include "state_tables.h"

/* 0x801012BC in DAT/ST0FT.BIN */
uint32_t g_unitGlowColors[8] = {
    1, 0, 0x10000, 0x10001, 0x100, 0x101, 0x10101, 0x10100,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_stage_units_6_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST12T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST13T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST14T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST16T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST1703T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST1704T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST1706T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST17T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST1902T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST19T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST21T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST26T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST28T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST2FT.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST3302T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST33T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST36T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST38T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST40T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST41T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST42T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST43T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST48T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST4DT.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST4ET.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST4FT.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST50T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST51T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {"DAT/ST55T.BIN", (void *)&g_unitGlowColors, sizeof(g_unitGlowColors)},
    {0},
};
