#include "frame_counter.h"
#include "game_macros.h"
#include "scalar_types.h"

extern uint32_t g_pulseColors[6];

/* 0x800F1B08 */
uint32_t GetPulsingColor(uint32_t phase, int brightness)
{
    uint32_t blend;
    int from;
    int to;
    uint32_t step;
    uint32_t colorIndex;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    step = g_frameCounter >> 4;
    blend = (g_frameCounter * 2) & 0x1f;
    colorIndex = step + phase;
    from = (colorIndex & 1) * 3;
    to = ((colorIndex + 1) & 1) * 3;
    red = (g_pulseColors[from] + ((g_pulseColors[to] - g_pulseColors[from]) * blend >> 5)) * brightness;
    green = (g_pulseColors[from + 1] + ((g_pulseColors[to + 1] - g_pulseColors[from + 1]) * blend >> 5)) * brightness;
    blue = (g_pulseColors[from + 2] + ((g_pulseColors[to + 2] - g_pulseColors[from + 2]) * blend >> 5)) * brightness;
    return ((red >> 4) & 0xff) | ((green << 4) & 0xff00) | (((blue >> 4) & 0xff) << 16);
}
