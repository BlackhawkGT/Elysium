#include "gray_particle_colors.h"

/* 0x801018B4 */
void MakeFadeLevelColorPair(uint32_t *colors, unsigned level)
{
    unsigned value, scaled;
    if (level > 7)
        scaled = 224;
    else
        scaled = level << 5;
    scaled *= 255;
    value = scaled >> 8;
    colors[0] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
    --level;
    if (level > 7)
        scaled = 224;
    else
        scaled = level << 5;
    scaled *= 255;
    value = scaled >> 8;
    colors[1] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
}
