#include "main_disc_sector_memory.h"

/* 0x800185B8 */
void BeginCompressedMemoryDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const uint8_t *source;
    uint32_t destination;

    state->skipSector = 0;
    state->header.memory.destination = sector->destination;
    state->header.memory.headerBytes = sector->headerBytes;
    destination = state->header.memory.destination;
    source = BeginBufferedDiscDecompression(state, (uint8_t *)destination, sector->sizeBytes, sector);
    ProcessCompressedDiscDataSector(state, source);
}

/* 0x80019190 */
void BeginCompressedDataBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const uint8_t *source;
    uint32_t destination = MAIN_DISC_SECTOR_DESTINATION_BASE;

    state->skipSector = 0;
    state->header.memory.destination = sector->destination;
    state->header.memory.headerBytes = sector->headerBytes;
    destination += sector->destination;
    source = BeginBufferedDiscDecompression(state, (uint8_t *)destination, sector->sizeBytes, sector);
    ProcessCompressedDiscDataSector(state, source);
}
