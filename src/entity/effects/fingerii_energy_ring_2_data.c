#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100F50 */
uint8_t g_risingPuffStartTimers[4] = {
    0,
    11,
    18,
    7,
};

/* 0x80100F54 */
signed char g_risingPuffStartHeights[4] = {
    0,
    58,
    90,
    38,
};

/* 0x80100F58 */
uint8_t g_risingPuffStartFramesLeft[4] = {
    64,
    53,
    46,
    57,
};

/* 0x80100F5C */
uint8_t g_risingPuffTextureU[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
