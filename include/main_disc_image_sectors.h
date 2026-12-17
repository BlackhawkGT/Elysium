#ifndef MML2_MAIN_DISC_IMAGE_SECTORS_H
#define MML2_MAIN_DISC_IMAGE_SECTORS_H

#include "main_disc_sector_blocks.h"

#define MAIN_DISC_IMAGE_BUFFER_ADDRESS FILE_MEMORY(0x801BE800u)

typedef struct MainDiscImageSector {
    uint32_t _00;
    uint32_t sizeBytes;
    uint32_t _08;
    ScreenRect image;
    ScreenRect region;
    uint8_t _1C[8];
    uint16_t headerBytes;
    uint8_t mode;
    uint8_t _27[9];
    uint8_t data[MAIN_DISC_SECTOR_DATA_BYTES];
} MainDiscImageSector;

void BeginDiscImageSector(DiscReadState *state, const MainDiscImageSector *sector);
void ProcessCompressedDiscImageSector(DiscReadState *state, const uint8_t *source);

#endif
