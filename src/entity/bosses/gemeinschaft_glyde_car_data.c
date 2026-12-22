#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD774 */
int16_t g_glydeCarDebrisShifts[8] = {
    192, 176, -192, 176, 0, 176, 192, 176,
};

/* 0x800FD784 */
uint16_t g_glydeCarDebrisHeadings[4] = {
    0,
    1536,
    1024,
    512,
};

/* 0x800FD78C */
uint32_t g_glydeCarBreakSounds[4] = {
    0x275,
    0x276,
    0x277,
    0x277,
};

/* 0x800FD79C */
int16_t g_glydeCarDebrisSpeeds[8] = {
    768, 352, 832, 256, 896, 224, 928, 400,
};

/* 0x800FD7C4 */
int16_t g_glydeCarPart7DebrisSpeeds[8] = {
    768, 352, 832, 256, 896, 224, 928, 400,
};
