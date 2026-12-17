#ifndef MML2_MAIN_DISC_SECTOR_MEMORY_H
#define MML2_MAIN_DISC_SECTOR_MEMORY_H

#include "main_disc_sector_blocks.h"

void BeginCompressedMemoryDiscSector(DiscReadState *state, const MainDiscSector *sector);
void BeginCompressedDataBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);
void ProcessCompressedDiscDataSector(DiscReadState *state, const uint8_t *bytes);

#endif
