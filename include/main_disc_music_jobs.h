#ifndef MML2_MAIN_DISC_MUSIC_JOBS_H
#define MML2_MAIN_DISC_MUSIC_JOBS_H

#include "main_disc_music_sectors.h"

typedef struct MainDiscMusicJob {
    uint8_t *destination;
    uint16_t _04;
    uint16_t sizeBytes;
    uint16_t slot;
    uint8_t musicId;
    uint8_t trackCount;
    uint32_t bufferOffset;
} MainDiscMusicJob;

extern MainDiscMusicJob g_discMusicJobs[2];

void BeginBufferedDiscMusicJobSector(DiscReadState *state, const MainDiscMusicSector *sector);
void CopyDiscMusicJobSector(DiscReadState *state, const uint8_t *source);
void FinishDiscMusicJobSector(DiscReadState *state, const void *source);

#endif
