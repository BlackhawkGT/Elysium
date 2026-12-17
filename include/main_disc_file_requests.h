#ifndef MML2_MAIN_DISC_FILE_REQUESTS_H
#define MML2_MAIN_DISC_FILE_REQUESTS_H

#include "main_disc.h"

void QueueDiscFile(uint32_t fileIndex);
void QueueDiscFileRange(uint32_t fileIndex, uint32_t sectorOffset, uint32_t sizeBytes);
void QueueDiscFileToMemory(uint32_t fileIndex, uint32_t destination);
void QueueDiscFileRangeToMemory(uint32_t fileIndex, uint32_t destination, uint32_t sectorOffset, uint32_t sizeBytes);
void QueueDiscSeek(uint32_t fileIndex);
void QueueDiscSeekFromSector(uint32_t fileIndex, uint32_t sectorOffset);

#endif
