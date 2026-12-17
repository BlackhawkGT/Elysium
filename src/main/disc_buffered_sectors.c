#include "main_disc_buffered_sectors.h"

/* 0x80018C14 */
void BeginCompressedModelBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const MainDiscSector *readSector = sector;
    uint32_t buffer;
    const uint8_t *source;
    state->skipSector = 0;
    state->header.memory.destination = sector->destination;
    state->header.memory.headerBytes = sector->headerBytes;
    if (((const MainBufferedDiscSector *)sector)->compressed.buffer == 0) {
        buffer = MAIN_DISC_MODEL_BUFFER_1;
        if (g_modelBufferIndex != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_0;
        }
    } else {
        buffer = MAIN_DISC_MODEL_BUFFER_0;
        if (g_modelBufferIndex != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_1;
        }
    }
    source = BeginBufferedDiscDecompression(state, (uint8_t *)(buffer + readSector->destination), readSector->sizeBytes,
                                            sector);
    ProcessCompressedDiscDataSector(state, source);
}

/* 0x80018CC8 */
void BeginCompressedMapBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const MainDiscSector *readSector = sector;
    uint32_t buffer;
    const uint8_t *source;
    state->skipSector = 0;
    state->header.memory.destination = sector->destination;
    state->header.memory.headerBytes = sector->headerBytes;
    if (((const MainBufferedDiscSector *)sector)->compressed.buffer == 0) {
        buffer = (uint32_t)g_mapFileBuffer1;
        if (g_mapBufferIndex != 0) {
            buffer = (uint32_t)g_mapFileBuffer0;
        }
    } else {
        buffer = (uint32_t)g_mapFileBuffer0;
        if (g_mapBufferIndex != 0) {
            buffer = (uint32_t)g_mapFileBuffer1;
        }
    }
    source = BeginBufferedDiscDecompression(state, (uint8_t *)(buffer + readSector->destination), readSector->sizeBytes,
                                            sector);
    ProcessCompressedDiscDataSector(state, source);
}

/* 0x80018AEC */
void BeginModelBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const MainBufferedDiscSector *buffered = (const MainBufferedDiscSector *)sector;
    uint32_t buffer;
    state->remainingBytes = buffered->sector.sizeBytes;
    if (buffered->plain.buffer == 0) {
        buffer = MAIN_DISC_MODEL_BUFFER_1;
        if (g_modelBufferIndex != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_0;
        }
        state->destination = (uint8_t *)buffer;
    } else {
        buffer = MAIN_DISC_MODEL_BUFFER_0;
        if (g_modelBufferIndex != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_1;
        }
        state->destination = (uint8_t *)buffer;
    }
    state->destination += buffered->sector.destination;
    state->skipSector = 0;
    CopyFirstDiscPayload(state, sector);
}

/* 0x80018B80 */
void BeginMapBufferDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
    const MainBufferedDiscSector *buffered = (const MainBufferedDiscSector *)sector;
    uint32_t buffer;
    state->remainingBytes = buffered->sector.sizeBytes;
    if (buffered->plain.buffer == 0) {
        buffer = (uint32_t)g_mapFileBuffer1;
        if (g_mapBufferIndex != 0) {
            buffer = (uint32_t)g_mapFileBuffer0;
        }
        state->destination = (uint8_t *)buffer;
    } else {
        buffer = (uint32_t)g_mapFileBuffer0;
        if (g_mapBufferIndex != 0) {
            buffer = (uint32_t)g_mapFileBuffer1;
        }
        state->destination = (uint8_t *)buffer;
    }
    state->destination += buffered->sector.destination;
    state->skipSector = 0;
    CopyFirstDiscPayload(state, sector);
}
