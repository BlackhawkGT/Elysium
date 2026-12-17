#ifndef MML2_DEBUG_FONT_H
#define MML2_DEBUG_FONT_H

#include "gpu_primitives.h"
#include "main_hardware.h"

typedef struct DebugGlyphPacket {
    PacketTag tag;
    uint8_t r0, g0, b0, code;
    int16_t x0, y0;
    uint8_t u0, v0;
    uint16_t clut;
} DebugGlyphPacket;

extern signed char g_debugFontBlinking;
extern signed char g_debugFontColorIndex;
extern signed char g_debugFontFrameTimer;
extern signed char g_debugFontFrameColor;
extern uint8_t g_debugTextColors[5];
extern uint16_t g_debugTextCluts[16];
void DrawDebugText(void);

#endif
