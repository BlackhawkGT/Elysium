#include "scalar_types.h"
#include "state_tables.h"

#if MML2_REGION_US
/* 0x8006B90C */
/* The width in pixels of each glyph of the proportional font. */
signed char g_optionFontGlyphWidths[108] = {
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 12, 12, 4,  10, 12, 12, 5, 5, 5,  7,  9,  8,  8,  8,  7,  7,  8,
    8,  2,  7,  8,  7,  10, 8,  8,  8,  9,  8,  8,  8,  8,  10, 10, 9, 8, 9,  7,  7,  7,  7,  7,  6,  7,  7,
    2,  5,  7,  2,  8,  7,  8,  7,  7,  5,  7,  6,  7,  6,  10, 7,  6, 7, 12, 12, 12, 8,  6,  12, 12, 10, 10,
    12, 12, 12, 12, 11, 12, 12, 12, 5,  8,  8,  12, 12, 11, 12, 12, 8, 8, 7,  10, 10, 12, 12, 12, 12, 8,  0,
};
#endif

/* 0x8006B68C */
const uint8_t g_messageGlyphPages[16] = {
    8, 9, 10, 11, 12, 22, 23, 24, 25, 26, 27, 28, 29, 30, 0, 0,
};

/* 0x8006B69C */
const uint16_t g_messageSpecialCluts[4] = {
    0x7ED0,
    0x7ED1,
    0x7ED2,
    0x7ED3,
};
