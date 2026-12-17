#include "main_disc_music_sectors.h"

/* 0x800187EC */
void BeginDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector)
{
    uint32_t slot;
    LoadedMusic *record;

    state->skipSector = 0;
    slot = sector->slot;
    state->region.resource.index = slot;
    state->region.resource.musicId = sector->musicId;
    state->header.memory.destination = sector->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS;
    state->region.resource.trackCount = 0;
    record = &g_loadedMusic[slot];
    if (record->musicId != sector->musicId || record->trackCount != 0) {
        state->remainingBytes = sector->sizeBytes;
        state->destination = (uint8_t *)state->header.memory.destination;
        CopyFirstDiscPayload(state, (const MainDiscSector *)sector);
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount - 1;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    }
}

/* 0x800188A4 */
void BeginCompressedDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector)
{
    uint32_t slot;
    LoadedMusic *record;
    const uint8_t *source = (const uint8_t *)sector;

    state->skipSector = 0;
    slot = sector->slot;
    state->region.resource.index = slot;
    state->region.resource.musicId = sector->musicId;
    state->header.memory.destination = sector->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS;
    state->region.resource.trackCount = 0;
    record = &g_loadedMusic[slot];
    if (record->musicId != sector->musicId || record->trackCount != 0) {
        state->header.memory.headerBytes = sector->headerBytes;
        source = BeginDiscDecompression(state, (uint8_t *)state->header.memory.destination, sector->sizeBytes,
                                        (const MainDiscSector *)sector);
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount;
    }
    ProcessCompressedDiscMusicSector(state, source);
}

/* 0x80018964 */
void BeginMultiTrackDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector)
{
    uint32_t slot;
    LoadedMusic *record;

    state->skipSector = 0;
    slot = sector->slot;
    state->region.resource.index = slot;
    state->region.resource.musicId = sector->musicId;
    state->header.memory.destination = sector->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS;
    state->region.resource.trackCount = sector->trackCount;
    record = &g_loadedMusic[slot];
    if (record->musicId != sector->musicId || record->trackCount == 0) {
        state->remainingBytes = sector->sizeBytes;
        state->destination = (uint8_t *)state->header.memory.destination;
        CopyFirstDiscPayload(state, (const MainDiscSector *)sector);
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount - 1;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    }
}

/* 0x80018A24 */
void BeginCompressedMultiTrackDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector)
{
    uint32_t slot;
    LoadedMusic *record;
    const uint8_t *source = (const uint8_t *)sector;

    state->skipSector = 0;
    slot = sector->slot;
    state->region.resource.index = slot;
    state->region.resource.musicId = sector->musicId;
    state->header.memory.destination = sector->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS;
    state->region.resource.trackCount = sector->trackCount;
    record = &g_loadedMusic[slot];
    if (record->musicId != sector->musicId || record->trackCount == 0) {
        state->header.memory.headerBytes = sector->headerBytes;
        source = BeginDiscDecompression(state, (uint8_t *)state->header.memory.destination, sector->sizeBytes,
                                        (const MainDiscSector *)sector);
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount;
    }
    ProcessCompressedDiscMusicSector(state, source);
}
