#include "main_video.h"

/* 0x80011584 */
void SetDrawBuffersClear(void)
{
    SetDrawBufferClear(g_drawBuffers);
    SetDrawBufferClear(g_drawBuffer1);
}
