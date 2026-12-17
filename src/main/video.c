#include "main_video.h"

/* 0x80011554 */
void SetDrawBufferScreenPosition(DrawBuffer *drawBuffer)
{
    int scaled = g_screenMode;
    int x = g_screenPositionX;

    if (scaled != 0) {
        x *= 2;
    }
    drawBuffer->display.screen.x = x;
    drawBuffer->display.screen.y = g_screenPositionY;
}
