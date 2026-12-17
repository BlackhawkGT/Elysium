#include "main_disc_sector_destinations.h"

/* 0x80018230 */
void BeginMemoryDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    state->remainingBytes = sector->sizeBytes;
    state->destination = (uint8_t *)sector->destination;
    state->skipSector = 0;
    CopyFirstDiscPayload(state, sector);
}

/* 0x80019148 */
void BeginDataBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    uint32_t sizeBytes = sector->sizeBytes;

    state->destination = (uint8_t *)MAIN_DISC_SECTOR_DESTINATION_BASE;
    state->remainingBytes = sizeBytes;
    state->destination = (uint8_t *)(sector->destination + MAIN_DISC_SECTOR_DESTINATION_BASE);
    state->skipSector = 0;
    CopyFirstDiscPayload(state, sector);
}
