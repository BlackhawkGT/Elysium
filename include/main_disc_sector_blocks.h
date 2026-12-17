#ifndef MML2_MAIN_DISC_SECTOR_BLOCKS_H
#define MML2_MAIN_DISC_SECTOR_BLOCKS_H

#include "main_disc_sector_destinations.h"

#define MAIN_DISC_BLOCK_BYTES 8192
#define MAIN_DISC_BLOCK_MASK 0x80000000u

typedef struct MainDiscCopyState {
    uint32_t totalBytes;
    uint8_t *destination;
    uint32_t *codes;
    uint32_t _0C;
    uint8_t *blockDestination;
    uint32_t mask;
    uint32_t flags;
    uint32_t blocksRemaining;
} MainDiscCopyState;

extern MainDiscCopyState g_discDecompressionState;

const uint8_t *BeginDiscDecompression(DiscReadState *state, uint8_t *destination, uint32_t sizeBytes,
                                      const MainDiscSector *sector);
const uint8_t *BeginBufferedDiscDecompression(DiscReadState *state, uint8_t *destination, uint32_t sizeBytes,
                                              const MainDiscSector *sector);

#endif
