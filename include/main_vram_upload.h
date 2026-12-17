#ifndef MML2_MAIN_VRAM_UPLOAD_H
#define MML2_MAIN_VRAM_UPLOAD_H

#include "gpu_primitives.h"
#include "draw_buffer_setup.h"

#define g_skipUpperVramStrip g_displayTransitionCounter
extern ScreenRect g_mainVramUploadRects[2];

void UploadVramStagingStrips(void);

#endif
