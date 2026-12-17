#ifndef MML2_MAIN_VRAM_STAGING_H
#define MML2_MAIN_VRAM_STAGING_H

#include "scalar_types.h"

typedef struct MainVramStagingBuffers {
    uint8_t pending[0x2000];
    uint16_t committed[4096];
} MainVramStagingBuffers;

extern MainVramStagingBuffers g_mainVramStagingBuffers;

void EnableVramStagingSemiTransparency(void);

#endif
