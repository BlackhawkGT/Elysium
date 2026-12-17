#include "scalar_types.h"
#include "state_tables.h"

/* 0x80106BF0 in DAT/ST14T.BIN */
uint32_t g_galgalfummiTongueColors[4] = {
    0x8040FF,
    0x400080,
    0x200040,
    0x400080,
};

/* 0x80106C00 in DAT/ST14T.BIN */
int16_t g_galgalfummiTongueScales[16] = {
    24, 48, 32, 24, 20, 17, 15, 14, 13, 13, 12, 12, 12, 12, 12, 13,
};

/* 0x80106C20 in DAT/ST14T.BIN */
int16_t g_galgalfummiTongueSmallScales[16] = {
    32, 48, 48, 36, 30, 27, 25, 24, 24, 24, 24, 24, 24, 24, 24, 26,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_galgalfummi_tongue_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiTongueColors, sizeof(g_galgalfummiTongueColors)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiTongueScales, sizeof(g_galgalfummiTongueScales)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiTongueSmallScales, sizeof(g_galgalfummiTongueSmallScales)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiTongueColors, sizeof(g_galgalfummiTongueColors)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiTongueScales, sizeof(g_galgalfummiTongueScales)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiTongueSmallScales, sizeof(g_galgalfummiTongueSmallScales)},
    {0},
};
