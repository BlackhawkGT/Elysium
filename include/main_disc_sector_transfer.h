#ifndef MML2_MAIN_DISC_SECTOR_TRANSFER_H
#define MML2_MAIN_DISC_SECTOR_TRANSFER_H

#include "main_disc_sector_copy.h"
#include "main_disc_sector_memory.h"

uint32_t DecompressDiscData(MainDiscCopyState *copy, const uint16_t *source, uint32_t count);

#endif
