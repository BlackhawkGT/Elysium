#ifndef MML2_MAIN_DISC_STREAM_BUFFERS_H
#define MML2_MAIN_DISC_STREAM_BUFFERS_H

#include "main_disc_sector_memory.h"
#include "main_disc_sector_copy.h"

#define MAIN_DISC_STREAM_BUFFER_STATE_ADDRESS FILE_MEMORY(0x8019E200u)
#define MAIN_DISC_STREAM_BUFFER_ADDRESS FILE_MEMORY(0x8019E700u)
#define MAIN_DISC_STREAM_BUFFER_SHIFT 14
#define MAIN_DISC_STREAM_BUFFER_COUNT 2

typedef union MainDiscStreamKind {
    uint32_t word;
    struct {
        uint8_t kind;
        signed char slot;
        uint8_t bufferStatus;
        uint8_t _03;
    } bytes;
} MainDiscStreamKind;

typedef struct MainDiscStreamHeader {
    MainDiscStreamKind kind;
    uint32_t part;
    uint8_t _08[0x14];
} MainDiscStreamHeader;

typedef struct MainDiscStreamSector {
    uint32_t _00;
    uint32_t sizeBytes;
    uint32_t sectorCount;
    MainDiscStreamHeader header;
    uint8_t _28[8];
    uint8_t data[MAIN_DISC_SECTOR_DATA_BYTES];
} MainDiscStreamSector;

typedef struct MainDiscStreamTransfer {
    MainDiscControl control;
    uint8_t _04[8];
    uint8_t *destination;
    uint32_t remainingBytes;
    uint32_t _14;
    MainDiscStreamHeader header;
    uint8_t _34[30];
    uint8_t skipSector;
    uint8_t _53[21];
} MainDiscStreamTransfer;

typedef struct MainDiscStreamBuffer {
    uint8_t active;
    uint8_t _01;
    uint8_t pending[2];
    uint32_t loadedPart;
    uint8_t _08[4];
    uint8_t status[2];
    uint8_t enabled;
    uint8_t _0F[5];
} MainDiscStreamBuffer;

typedef struct MainDiscStreamBuffers {
    uint32_t _00[2];
    MainDiscStreamBuffer buffers[MAIN_DISC_STREAM_BUFFER_COUNT];
} MainDiscStreamBuffers;

#define g_discStreamBuffers (*(MainDiscStreamBuffers *)MAIN_DISC_STREAM_BUFFER_STATE_ADDRESS)

void CopyDiscStreamSector(MainDiscStreamTransfer *state, const uint8_t *source);

#endif
