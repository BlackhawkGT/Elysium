#include "ps1_libgpu.h"
#include "main_disc_sector_transfer.h"
#include "main_disc_image_sectors.h"
#include "main_disc_image_header.h"
#include "main_resource_tables.h"
#include "game_globals.h"
#include "game_functions.h"
#include "render_functions.h"
#include "libgpu.h"

#define MAIN_DISC_CODE_BUFFER_0 FILE_MEMORY(0x801CC800u)
#define MAIN_DISC_CODE_BUFFER_1 FILE_MEMORY(0x801D6800u)

/* 0x800182FC */
void BeginDirectDiscImageSector(DiscReadState *state, const MainDiscImageSector *sector)
{
    int row;
    int y;

    state->skipSector = 0;
    state->header.image.x = sector->image.x;
    state->header.image.y = sector->image.y;
    state->header.image.w = sector->image.w;
    state->header.image.h = sector->image.h;
    state->imageMode = sector->mode;
    if (state->header.image.w != 0) {
        switch (state->imageMode) {
            case 0:
                LoadImage(&state->header.image, (unsigned long *)sector->data);
                break;
            case 1:
                row = state->header.image.y - 240;
                Copy32ByteUnits(sector->data, g_vramStagingRows + (row * 256 + state->header.image.x) * 2,
                                state->header.image.w >> 4);
                g_vramStagingDirtyRows |= ((1 << state->header.image.h) - 1) << row;
                break;
            case 2:
                y = state->header.image.y;
                row = y - 496;
                Copy32ByteUnits(sector->data, g_vramStagingRows + (row * 256 + 2048 + state->header.image.x) * 2,
                                state->header.image.w >> 4);
                g_vramStagingDirtyRows |= ((1 << state->header.image.h) - 1) << (y - 488);
                break;
        }
    }
    if (sector->region.w == 0) {
        state->control.bytes.sectorActive = 0;
    } else {
        state->imageBlock.x = state->region.image.x = sector->region.x;
        state->imageBlock.y = state->region.image.y = sector->region.y;
        state->region.image.w = state->imageBlock.w = sector->region.w;
        state->region.image.h = sector->region.h;
        state->imageBlock.h = MAIN_DISC_SECTOR_BYTES / (state->imageBlock.w * 2);
    }
}

/* 0x80018614 */
const uint8_t *BeginDiscDecompression(DiscReadState *state, uint8_t *destination, uint32_t sizeBytes,
                                      const MainDiscSector *sector)
{
    MainDiscCopyState *copy = &g_discDecompressionState;

    copy->destination = destination;
    copy->blockDestination = destination;
    copy->totalBytes = sizeBytes;
    copy->codes = (uint32_t *)MAIN_DISC_CODE_BUFFER_0;
    state->destination = (uint8_t *)MAIN_DISC_CODE_BUFFER_0;
    copy->mask = MAIN_DISC_BLOCK_MASK;
    copy->blocksRemaining = copy->totalBytes / MAIN_DISC_BLOCK_BYTES + (copy->totalBytes % MAIN_DISC_BLOCK_BYTES != 0);
    state->blockBytes = MAIN_DISC_SECTOR_DATA_BYTES;
    return sector->data;
}

/* 0x80018670 */
const uint8_t *BeginBufferedDiscDecompression(DiscReadState *state, uint8_t *destination, uint32_t sizeBytes,
                                              const MainDiscSector *sector)
{
    MainDiscCopyState *copy = &g_discDecompressionState;

    copy->destination = destination;
    copy->blockDestination = destination;
    copy->totalBytes = sizeBytes;
    copy->codes = (uint32_t *)MAIN_DISC_CODE_BUFFER_1;
    state->destination = (uint8_t *)MAIN_DISC_CODE_BUFFER_1;
    copy->mask = MAIN_DISC_BLOCK_MASK;
    copy->blocksRemaining = copy->totalBytes / MAIN_DISC_BLOCK_BYTES + (copy->totalBytes % MAIN_DISC_BLOCK_BYTES != 0);
    state->blockBytes = MAIN_DISC_SECTOR_DATA_BYTES;
    return sector->data;
}

/* 0x8001940C */
void ProcessCompressedDiscImageSector(DiscReadState *state, const uint8_t *source)
{
    MainDiscCopyState *copy = &g_discDecompressionState;
    const uint16_t *input;
    uint16_t *destination;
    uint16_t blockBytes;
    uint16_t headerBytes;
    uint32_t index;
    uint16_t wordCount = MAIN_DISC_SECTOR_BYTES / 2;
    uint32_t pixelBytes;
    int16_t width;
    int row;
    int y;

    if (state->control.bytes.headerCopied == 0) {
        headerBytes = state->imageHeaderBytes;
        blockBytes = state->blockBytes;
        if (headerBytes > blockBytes) {
            Copy16ByteUnits(source, state->destination, blockBytes / 16);
            state->destination += state->blockBytes;
            state->imageHeaderBytes -= state->blockBytes;
            state->blockBytes = MAIN_DISC_SECTOR_BYTES;
            return;
        }
        destination = (uint16_t *)state->destination;
        input = (const uint16_t *)source;
        index = 0;
        if (headerBytes / 2 != 0) {
            do {
                *destination++ = *input++;
                index++;
            } while (index < state->imageHeaderBytes / 2);
        }
        source += state->imageHeaderBytes;
        copy->flags = *copy->codes++;
        state->control.bytes.headerCopied = 1;
        wordCount = ((uint32_t)state->blockBytes - state->imageHeaderBytes) / 2;
        DrawSync(0);
    }
    if (wordCount != 0 && DecompressDiscData(copy, (const uint16_t *)source, wordCount) != 0) {
        width = state->header.image.w;
        pixelBytes = (width << 1) * state->header.image.h;
        state->control.bytes.sectorActive = 0;
        if (pixelBytes != 0) {
            switch (state->imageMode) {
                case 0:
                    LoadImage(&state->header.image, (unsigned long *)MAIN_DISC_IMAGE_BUFFER_ADDRESS);
                    break;
                case 1:
                    row = state->header.image.y - 240;
                    Copy32ByteUnits((const void *)MAIN_DISC_IMAGE_BUFFER_ADDRESS,
                                    g_vramStagingRows + (row * 256 + state->header.image.x) * 2, width >> 4);
                    g_vramStagingDirtyRows |= ((1 << state->header.image.h) - 1) << row;
                    break;
                case 2:
                    y = state->header.image.y;
                    row = y - 496;
                    Copy32ByteUnits((const void *)MAIN_DISC_IMAGE_BUFFER_ADDRESS,
                                    g_vramStagingRows + (row * 256 + 2048 + state->header.image.x) * 2, width >> 4);
                    g_vramStagingDirtyRows |= ((1 << state->header.image.h) - 1) << (y - 488);
                    break;
            }
        }
        LoadImage(&state->region.image, (unsigned long *)(MAIN_DISC_IMAGE_BUFFER_ADDRESS + pixelBytes));
    }
}

/* 0x80019690 */
void ProcessCompressedDiscDataSector(DiscReadState *state, const uint8_t *bytes)
{
    MainDiscCopyState *copy = &g_discDecompressionState;
    const uint16_t *input;
    uint16_t *destination;
    uint16_t blockBytes;
    uint16_t headerBytes;
    uint32_t index;
    uint16_t wordCount = MAIN_DISC_SECTOR_BYTES / 2;

    if (state->control.bytes.headerCopied == 0) {
        headerBytes = state->header.memory.headerBytes;
        blockBytes = state->blockBytes;
        if (headerBytes > blockBytes) {
            Copy16ByteUnits(bytes, state->destination, blockBytes / 16);
            state->destination += state->blockBytes;
            state->header.memory.headerBytes -= state->blockBytes;
            state->blockBytes = MAIN_DISC_SECTOR_BYTES;
            return;
        }
        destination = (uint16_t *)state->destination;
        input = (const uint16_t *)bytes;
        index = 0;
        if (headerBytes / 2 != 0) {
            do {
                *destination++ = *input++;
                index++;
            } while (index < state->header.memory.headerBytes / 2);
        }
        bytes += state->header.memory.headerBytes;
        copy->flags = *copy->codes++;
        state->control.bytes.headerCopied = 1;
        wordCount = ((uint32_t)state->blockBytes - state->header.memory.headerBytes) / 2;
    }
    if (wordCount != 0 && DecompressDiscData(copy, (const uint16_t *)bytes, wordCount) != 0) {
        state->control.bytes.sectorActive = 0;
    }
}

/* 0x80019AA0 */
void ProcessCompressedDiscMusicSector(DiscReadState *state, const uint8_t *source)
{
    if (state->skipSector != 0) {
        state->remainingBytes--;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else {
        ProcessCompressedDiscDataSector(state, source);
        if (state->control.bytes.sectorActive == 0) {
            LoadedMusic *record = &g_loadedMusic[state->region.resource.index];

            record->musicId = state->region.resource.musicId;
            record->trackCount = state->region.resource.trackCount;
            record->address = state->header.memory.destination;
        }
    }
}
