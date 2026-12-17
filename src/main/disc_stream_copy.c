#include "main_disc_stream_buffers.h"

/* 0x80019F40 */
void CopyDiscStreamSector(MainDiscStreamTransfer *state, const uint8_t *source)
{
    uint32_t bytes = state->remainingBytes;
    int index;
    int previous;
    uint8_t byte;
    uint8_t *destination;
    uint32_t part;
    MainDiscStreamBuffer *buffer;

    if (bytes > MAIN_DISC_SECTOR_BYTES) {
        Copy16ByteUnits(source, state->destination, MAIN_DISC_SECTOR_BYTES / 16);
        state->remainingBytes -= MAIN_DISC_SECTOR_BYTES;
        state->destination += MAIN_DISC_SECTOR_BYTES;
        return;
    }
    index = (int)bytes - 1;
    if (bytes != 0) {
        do {
            byte = *source++;
            previous = index;
            destination = state->destination;
            index--;
            *destination = byte;
            state->destination = destination + 1;
        } while (previous != 0);
    }
    index = state->header.kind.bytes.slot;
    buffer = &g_discStreamBuffers.buffers[index];
    buffer->status[buffer->active] = state->header.kind.bytes.bufferStatus;
    part = state->header.part;
    buffer->enabled = 1;
    buffer->loadedPart = part;
    state->control.bytes.sectorActive = 0;
}

/* 0x800191F0 */
void BeginDiscStreamSector(MainDiscStreamTransfer *state, const MainDiscStreamSector *sector)
{
    unsigned slot;
    MainDiscStreamBuffer *buffer;
    MainDiscStreamBuffers *buffers = &g_discStreamBuffers;

    if (sector->header.kind.bytes.kind == 0) {
        slot = sector->header.kind.bytes.slot;
        buffer = &g_discStreamBuffers.buffers[slot];
        state->header = sector->header;
        state->remainingBytes = sector->sizeBytes;
        state->destination = (uint8_t *)MAIN_DISC_STREAM_BUFFER_ADDRESS +
                             ((buffer->active * MAIN_DISC_STREAM_BUFFER_COUNT + slot) << MAIN_DISC_STREAM_BUFFER_SHIFT);
        state->skipSector = 0;
        CopyFirstDiscPayload((DiscReadState *)state, (const MainDiscSector *)sector);
        return;
    }
    slot = MAIN_DISC_STREAM_BUFFER_COUNT;
    while (slot-- > 0) {
        buffer = &buffers->buffers[slot];
        if (buffer->enabled != 0) {
            buffer->pending[buffer->active] = 1;
            buffer->active ^= 1;
        }
    }
    state->control.bytes.sectorActive = 0;
}
