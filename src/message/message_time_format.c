#include "message_format.h"
#include "scalar_types.h"

#define TIME_GLYPH_COLON 0x13
#define TIME_GLYPH_APOSTROPHE 0x0C
#define TIME_GLYPH_MINUS 0x4F
#define TIME_GLYPH_SPACE (g_englishVersion ? 0x50 : 0x4C)
/* The Japanese double quote takes two bytes. */
#define TIME_GLYPH_QUOTE_PREFIX 0xF8
#define TIME_GLYPH_QUOTE (g_englishVersion ? 0x5A : 0x1E)

/* 0x8004D534 */
int FormatTimeText(int value, char *output, uint8_t mode)
{
    signed char hours, minutes, seconds, fraction, digit;
    uint8_t low;
    if (value < 0)
        mode = 2;
    switch (mode) {
        case 0:
            /* Frames, capped at 99:59:59. */
            if (value >= 21600000)
                value = 21599999;
            hours = (signed char)(value / 216000);
            minutes = (signed char)((value % 216000) / 3600);
            seconds = (signed char)((value % 3600) / 60);
            *output++ = hours / 10;
            *output++ = hours % 10;
            *output++ = TIME_GLYPH_COLON;
            *output++ = minutes / 10;
            *output++ = minutes % 10;
            *output++ = TIME_GLYPH_COLON;
            *output++ = seconds / 10;
            *output++ = seconds % 10;
            return 8;
        case 1:
            low = (uint8_t)value & 0xF;
            value >>= 4;
            minutes = (signed char)((value % 216000) / 3600);
            seconds = (signed char)((value % 3600) / 60);
            fraction = (signed char)(((signed char)((value % 60) / 6)) * 10 + low);
            digit = minutes / 10;
            if (digit)
                *output++ = digit;
            else
                *output++ = TIME_GLYPH_SPACE;
            *output++ = minutes % 10;
            *output++ = TIME_GLYPH_APOSTROPHE;
            *output++ = seconds / 10;
            *output++ = seconds % 10;
            if (!g_englishVersion) {
                *output++ = TIME_GLYPH_QUOTE_PREFIX;
            }
            *output++ = TIME_GLYPH_QUOTE;
            *output++ = fraction / 10;
            *output++ = fraction % 10;
            return g_englishVersion ? 8 : 9;
        default:
            *output++ = TIME_GLYPH_MINUS;
            *output++ = TIME_GLYPH_MINUS;
            *output++ = TIME_GLYPH_COLON;
            *output++ = TIME_GLYPH_MINUS;
            *output++ = TIME_GLYPH_MINUS;
            *output++ = TIME_GLYPH_COLON;
            *output++ = TIME_GLYPH_MINUS;
            *output++ = TIME_GLYPH_MINUS;
            break;
    }
    return 8;
}
