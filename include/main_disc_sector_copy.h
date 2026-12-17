#ifndef MML2_MAIN_DISC_SECTOR_COPY_H
#define MML2_MAIN_DISC_SECTOR_COPY_H

#include "main_disc_sector_destinations.h"

void Copy16ByteUnits(const void *source, void *destination, uint32_t blockCount);

#endif
