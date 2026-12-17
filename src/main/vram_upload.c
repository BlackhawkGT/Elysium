#include "ps1_libgpu.h"
#include "main_vram_upload.h"
#include "main_vram_staging.h"
#include "main_video.h"
#include "libgpu.h"

ScreenRect g_mainVramUploadRects[2] = { { 0, 240, 256, 8 }, { 0, 496, 256, 8 } };

/* 0x80015AC4 */
void UploadVramStagingStrips(void)
{
    if (g_skipUpperVramStrip == 0 && g_screenMode == 0)
        LoadImage(&g_mainVramUploadRects[0], (unsigned long *)&g_mainVramStagingBuffers.committed[0]);
    LoadImage(&g_mainVramUploadRects[1], (unsigned long *)&g_mainVramStagingBuffers.committed[2048]);
}
