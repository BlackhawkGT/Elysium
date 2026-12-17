#ifndef MML2_MAIN_DISC_SECTOR_DESTINATIONS_H
#define MML2_MAIN_DISC_SECTOR_DESTINATIONS_H

#include "main_state_words.h"

#define MAIN_DISC_SECTOR_BYTES 2048
#define MAIN_DISC_SECTOR_DATA_BYTES 2000
#define MAIN_DISC_SECTOR_DESTINATION_BASE FILE_MEMORY(0x8010C000u)

typedef struct MainDiscSector {
    uint32_t _00;
    uint32_t sizeBytes;
    uint8_t _08[4];
    uint32_t destination;
    uint16_t headerBytes;
    uint8_t _12[0x1E];
    uint8_t data[MAIN_DISC_SECTOR_DATA_BYTES];
} MainDiscSector;

void BeginMemoryDiscSector(DiscReadState *state, const MainDiscSector *sector);
int CopyFirstDiscPayload(DiscReadState *state, const MainDiscSector *sector);
void BeginDataBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);

#endif
