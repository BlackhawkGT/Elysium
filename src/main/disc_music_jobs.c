#include "main_disc_music_jobs.h"
#include "main_disc_music_sectors.h"
#include "main_disc_sector_copy.h"
#include "game_globals.h"
#include "main_disc_buffers.h"

/* 0x80019E94 */
void FinishDiscMusicJobSector(DiscReadState *state, const void *source)
{
    int index;
    MainDiscMusicJob *job;

    if (state->skipSector != 0) {
        state->remainingBytes--;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else {
        ProcessCompressedDiscDataSector(state, source);
        if (state->control.bytes.sectorActive == 0) {
            index = GetFreeMusicJobSlot();
            g_discAudioJobsReady.ready.musicJobs[index] = 1;
            job = &g_discMusicJobs[index];
            job->bufferOffset = state->bufferOffset;
            state->bufferOffset += job->sizeBytes;
        }
    }
}

/* 0x80019D94 */
void CopyDiscMusicJobSector(DiscReadState *state, const uint8_t *source)
{
    uint32_t bytes;
    uint32_t size;
    uint32_t count;
    int index;
    MainDiscMusicJob *job;

    if (state->skipSector != 0) {
        state->remainingBytes--;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else {
        bytes = state->remainingBytes;
        if (bytes > MAIN_DISC_SECTOR_BYTES) {
            Copy16ByteUnits(source, state->destination, MAIN_DISC_SECTOR_BYTES / 16);
            state->remainingBytes -= MAIN_DISC_SECTOR_BYTES;
            state->destination += MAIN_DISC_SECTOR_BYTES;
            return;
        }
        for (count = 0; count < state->remainingBytes; count++) {
            *state->destination++ = *source++;
        }
        index = GetFreeMusicJobSlot();
        g_discAudioJobsReady.ready.musicJobs[index] = 1;
        job = &g_discMusicJobs[index];
        size = job->sizeBytes;
        job->bufferOffset = state->bufferOffset;
        state->control.bytes.sectorActive = 0;
        state->bufferOffset += size;
    }
}
