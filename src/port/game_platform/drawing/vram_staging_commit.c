#include <string.h>

#include "main_disc_image_header.h"
#include "main_game_loop.h"
#include "main_vram_staging.h"

/* 0x800159C0 (both versions). C for the original's hand-written assembly. Each changed 0x200-byte block of the pending
   half, by bit n of g_vramStagingDirtyRows, is copied to the committed half, then the bits are cleared. */
void CommitDirtyVramStagingRows(void)
{
    uint32_t dirty = g_vramStagingDirtyRows;
    uint8_t *committed = (uint8_t *)g_mainVramStagingBuffers.committed;
    int block;

    for (block = 0; block < 16; block++, dirty >>= 1) {
        if (dirty & 1) {
            memcpy(committed + block * 0x200, g_mainVramStagingBuffers.pending + block * 0x200, 0x200);
        }
    }
    g_vramStagingDirtyRows = 0;
}
