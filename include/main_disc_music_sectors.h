#ifndef MML2_MAIN_DISC_MUSIC_SECTORS_H
#define MML2_MAIN_DISC_MUSIC_SECTORS_H

#include "main_disc_resource_completion.h"

#define MAIN_DISC_MUSIC_BUFFER_ADDRESS FILE_MEMORY(0x801A1B48u)

typedef struct MainDiscMusicSector {
    uint32_t _00;
    uint32_t sizeBytes;
    uint32_t sectorCount;
    uint32_t destination;
    uint16_t headerBytes;
    uint16_t _12;
    uint16_t slot;
    uint16_t musicId;
    uint16_t trackCount;
    uint8_t _1A[22];
    uint8_t data[MAIN_DISC_SECTOR_DATA_BYTES];
} MainDiscMusicSector;

void BeginDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector);
void BeginCompressedDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector);
void BeginMultiTrackDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector);

#endif
