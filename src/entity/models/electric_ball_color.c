#include "scalar_types.h"

/* 0x800F3A00 */
void GetElectricBallBlinkColor(uint32_t *out, unsigned life, unsigned mode)
{
    unsigned level;
    unsigned yellow;
    unsigned blue;

    if (life > 15)
        level = 0;
    else if (life > 7)
        level = (15 - life) << 5;
    else
        level = life << 5;
    level = (level << 8) - level;
    yellow = level >> 8;
    blue = level >> 8;
    if (!(mode & 1))
        *out = yellow | ((yellow & 0xff) << 8) | ((yellow & 0xfe) << 15);
    else
        *out = (level >> 9) | ((blue & 0xfe) << 7) | ((blue & 0xff) << 16);
}
