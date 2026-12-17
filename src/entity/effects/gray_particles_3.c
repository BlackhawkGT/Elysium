#include "gray_particle_colors.h"

/* 0x800EF164 */
void MakeGrayLevelColors(uint32_t *colors, unsigned level)
{
    unsigned scaled;
    unsigned value;
    colors[0] = level << 5;
    scaled = colors[0] * 255;
    value = scaled >> 8;
    colors[1] = value | (value << 8) | (value << 16);
    value = scaled >> 8;
    colors[0] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
}
