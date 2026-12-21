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
