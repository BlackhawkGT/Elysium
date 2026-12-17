#ifndef MML2_MAIN_DISC_SOUND_JOBS_H
#define MML2_MAIN_DISC_SOUND_JOBS_H

#include "main_disc_sector_memory.h"
#include "main_disc_sector_copy.h"
#include "main_disc_queue_state.h"

typedef struct MainDiscSoundSector {
    uint32_t _00;
    uint32_t sizeBytes;
    uint32_t sectorCount;
    uint16_t bank;
    uint16_t tag;
    uint32_t spuOffset;
    uint32_t headerBytes;
    uint32_t sampleBytes;
    uint16_t instrumentCount;
    uint8_t volume;
    uint8_t mode;
    uint8_t _20[16];
    uint8_t data[MAIN_DISC_SECTOR_DATA_BYTES];
} MainDiscSoundSector;

extern uint32_t g_soundBankSpuAddresses[];

typedef struct MainDiscSoundJob {
    uint16_t bank;
    uint16_t tag;
    uint32_t spuAddress;
    uint32_t headerBytes;
    uint32_t sampleBytes;
    uint16_t instrumentCount;
    uint8_t volume;
    uint8_t mode;
    uint32_t headerOffset;
    uint32_t sampleOffset;
} MainDiscSoundJob;
extern MainDiscSoundJob g_discSoundJobs[];
#define MAIN_DISC_SOUND_SAMPLE_BUFFER_ADDRESS FILE_MEMORY(0x801BE800u)
#define MAIN_DISC_SOUND_HEADER_BUFFER_0 FILE_MEMORY(0x80134800u)
#define MAIN_DISC_SOUND_HEADER_BUFFER_1 FILE_MEMORY(0x8014C800u)

void ProcessDiscSoundJobSector(DiscReadState *state, const uint8_t *source);
int CopyDiscSoundJobHeader(DiscReadState *state, const uint8_t *source, uint32_t bytes);

#endif
