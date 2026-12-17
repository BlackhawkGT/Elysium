#include "main_disc_payload_copy.h"

/* 0x80019308 */
void CopyDiscPayload(DiscReadState *state, const uint8_t *source)
{
    const uint8_t *input;
    uint32_t remaining = state->remainingBytes;
    uint32_t copied;
    uint8_t byte;
    uint8_t *destination;

    if (remaining > MAIN_DISC_SECTOR_BYTES) {
        Copy16ByteUnits(source, state->destination, MAIN_DISC_SECTOR_BYTES / 16);
        state->remainingBytes -= MAIN_DISC_SECTOR_BYTES;
        state->destination += MAIN_DISC_SECTOR_BYTES;
        return;
    }
    input = source;
    copied = 0;
    if (remaining != 0) {
        do {
            byte = *input++;
            destination = state->destination;
            copied++;
            *destination = byte;
            state->destination = destination + 1;
        } while (copied < state->remainingBytes);
    }
    state->control.bytes.sectorActive = 0;
}
