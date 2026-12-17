#include "main_disc_sector_copy.h"

/* 0x80018264 */
int CopyFirstDiscPayload(DiscReadState *state, const MainDiscSector *sector)
{
    uint32_t remaining = state->remainingBytes;
    const uint8_t *source = sector->data;
    int count;
    int previous;
    uint8_t byte;
    uint8_t *destination;

    if (remaining > MAIN_DISC_SECTOR_DATA_BYTES) {
        Copy16ByteUnits(source, state->destination, MAIN_DISC_SECTOR_DATA_BYTES / 16);
        state->remainingBytes -= MAIN_DISC_SECTOR_DATA_BYTES;
        state->destination += MAIN_DISC_SECTOR_DATA_BYTES;
        return 0;
    }
    count = (int)remaining - 1;
    if (remaining != 0) {
        do {
            byte = *source++;
            previous = count;
            destination = state->destination;
            count--;
            *destination = byte;
            state->destination = destination + 1;
        } while (previous != 0);
    }
    state->control.bytes.sectorActive = 0;
    return 1;
}
