#include "main_disc_music_jobs.h"
#include "main_disc_music_sectors.h"
#include "main_disc_sector_copy.h"
#include "game_globals.h"
#include "main_disc_buffers.h"
#include "main_disc_sector_blocks.h"

/* 0x80018ED8 */
void BeginBufferedDiscMusicJobSector(DiscReadState *state, const MainDiscMusicSector *sector)
{
    int index = GetFreeMusicJobSlot();
    MainDiscMusicJob *job;
    uint32_t buffer;
    uint32_t slot;
    uint32_t size;

    state->skipSector = 0;
    slot = sector->slot;
    job = &g_discMusicJobs[index];
    job->slot = slot;
    job->musicId = (uint8_t)sector->musicId;
    job->destination = (uint8_t *)(sector->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS);
    job->trackCount = (uint8_t)sector->trackCount;
    if (g_loadedMusic[slot].musicId != sector->musicId || g_loadedMusic[slot].trackCount == 0) {
        size = sector->sizeBytes;
        state->remainingBytes = size;
        job->sizeBytes = size;
        buffer = MAIN_DISC_MODEL_BUFFER_1;
        if (g_modelBufferIndex != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_0;
        }
        state->destination = (uint8_t *)buffer;
        state->destination = (uint8_t *)(buffer + state->bufferOffset);
        if (CopyFirstDiscPayload(state, (const MainDiscSector *)sector) == 0) {
            return;
        }
        g_discAudioJobsReady.ready.musicJobs[index] = 1;
        job->bufferOffset = state->bufferOffset;
        state->bufferOffset += job->sizeBytes;
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount - 1;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    }
}

/* 0x80019028 */
/* Fills in the next music load from the sector's header, then decodes the sector into the model buffer not in use. If
   this music is already loaded in its place, the remaining sectors are only counted down instead. */
void BeginCompressedBufferedDiscMusicJobSector(DiscReadState *state, const MainDiscSector *sector)
{
    MainDiscMusicJob *job = &g_discMusicJobs[GetFreeMusicJobSlot()];
    const MainDiscMusicSector *music = (const MainDiscMusicSector *)sector;
    uint32_t slot;
    LoadedMusic *record;

    state->skipSector = 0;
    slot = music->slot;
    job->slot = slot;
    job->musicId = music->musicId;
    job->destination = (uint8_t *)(music->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS);
    job->trackCount = music->trackCount;
    job->sizeBytes = music->sizeBytes;
    record = &g_loadedMusic[slot];
    if (record->musicId != music->musicId || record->trackCount == 0) {
        state->header.memory.headerBytes = music->headerBytes;
        sector = (const MainDiscSector *)BeginDiscDecompression(
            state,
            (g_modelBufferIndex != 0 ? (uint8_t *)MAIN_DISC_MODEL_BUFFER_0 : (uint8_t *)MAIN_DISC_MODEL_BUFFER_1) +
                state->bufferOffset,
            music->sizeBytes, sector);
    } else {
        state->skipSector = 1;
        state->remainingBytes = music->sectorCount;
    }
    FinishDiscMusicJobSector(state, sector);
}
