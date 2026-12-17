#include "main_vram_staging.h"

/* 0x80015B1C */
void EnableVramStagingSemiTransparency(void)
{
    int i;
    for (i = 0; i < 4096; i++) {
        unsigned int pixel = g_mainVramStagingBuffers.committed[i];
        if (pixel != 0) {
            if (pixel == 0x8000) {
                g_mainVramStagingBuffers.committed[i] = 0;
            } else {
                g_mainVramStagingBuffers.committed[i] = pixel | 0x8000;
            }
        }
    }
}
