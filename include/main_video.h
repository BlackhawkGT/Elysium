#ifndef MML2_MAIN_VIDEO_H
#define MML2_MAIN_VIDEO_H

#include "draw_env.h"

extern uint8_t g_screenMode;
extern int16_t g_screenPositionX;
extern uint16_t g_screenPositionY;
extern DrawBuffer g_drawBuffers[2];
extern DrawBuffer *g_currentDrawBuffer;

#define g_drawBuffer1 (g_drawBuffers + 1)

void SetDrawBufferScreenPosition(DrawBuffer *drawBuffer);
void SetDrawBufferClear(DrawBuffer *drawBuffer);
void SetDrawBuffersClear(void);

#endif
