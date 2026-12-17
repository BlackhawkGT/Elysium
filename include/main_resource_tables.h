#ifndef MML2_MAIN_RESOURCE_TABLES_H
#define MML2_MAIN_RESOURCE_TABLES_H

#include "scalar_types.h"

typedef struct LoadedMusic {
    uint16_t musicId;
    uint16_t trackCount;
    uintptr_t address;
} LoadedMusic;

extern LoadedMusic g_loadedMusic[4]; /* 0x800790E8 */

int FindLoadedSingleTrackMusic(int musicId);
int FindLoadedMultiTrackMusic(int musicId);

#endif
