#include "main_disc_sound_jobs.h"
#include "game_globals.h"

/* 0x80019B38 */
int CopyDiscSoundJobHeader(DiscReadState *state, const uint8_t *source, uint32_t bytes)
{
    uint32_t count;
    uint32_t sampleBytes;
    int index;
    if (bytes < state->remainingBytes) {
        Copy16ByteUnits(source, state->destination, (int)bytes >> 4);
        state->remainingBytes -= bytes;
        state->destination += bytes;
    } else {
        for (count = 0; count < state->remainingBytes; count++) {
            *state->destination++ = *source++;
        }
        index = GetFreeSoundJobSlot();
        sampleBytes = g_discSoundJobs[index].sampleBytes;
        state->control.bytes.headerCopied = 1;
        state->remainingBytes = sampleBytes;
        return 1;
    }
    return 0;
}

/* 0x80019C08 */
void ProcessDiscSoundJobSector(DiscReadState *state, const uint8_t *source)
{
    uint32_t bytes;
    uint32_t count;
    int index;
    MainDiscSoundJob *job;
    if (state->skipSector != 0) {
        state->remainingBytes--;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else {
        switch (state->control.bytes.headerCopied) {
            case 0:
                CopyDiscSoundJobHeader(state, source, MAIN_DISC_SECTOR_BYTES);
                return;
            case 1:
                state->control.bytes.headerCopied = 2;
                state->destination = (uint8_t *)(state->soundSampleOffset + MAIN_DISC_SOUND_SAMPLE_BUFFER_ADDRESS);
            case 2:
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
                index = GetFreeSoundJobSlot();
                g_discAudioJobsReady.ready.soundJobs[index] = 1;
                job = &g_discSoundJobs[index];
                job->headerOffset = state->soundHeaderOffset;
                job->sampleOffset = state->soundSampleOffset;
                state->soundHeaderOffset += job->headerBytes;
                state->soundSampleOffset += job->sampleBytes;
                state->control.bytes.sectorActive = 0;
                return;
        }
    }
}

#define MAIN_DISC_SECTOR_HEADER_BYTES (MAIN_DISC_SECTOR_BYTES - MAIN_DISC_SECTOR_DATA_BYTES)

/* 0x80018D7C */
void BeginDiscSoundJobSector(DiscReadState *state, const uint8_t *data)
{
    const MainDiscSoundSector *sector = (const MainDiscSoundSector *)data;
    MainDiscSoundJob *job = &g_discSoundJobs[GetFreeSoundJobSlot()];
    uint16_t tag;

    state->skipSector = 0;
    tag = sector->tag;
    job->tag = tag;
    job->bank = sector->bank;
    job->spuAddress = g_soundBankSpuAddresses[job->bank] + sector->spuOffset;
    job->headerBytes = sector->headerBytes;
    job->sampleBytes = sector->sampleBytes;
    job->instrumentCount = sector->instrumentCount;
    job->volume = sector->volume;
    job->mode = sector->mode;
    if (tag == 0 || g_soundBanks[job->bank].tag != tag) {
        state->remainingBytes = job->headerBytes;
        state->destination =
            (uint8_t *)(state->soundHeaderOffset +
                        (g_modelBufferIndex != 0 ? MAIN_DISC_SOUND_HEADER_BUFFER_0 : MAIN_DISC_SOUND_HEADER_BUFFER_1));
        data += MAIN_DISC_SECTOR_HEADER_BYTES;
        CopyDiscSoundJobHeader(state, data, MAIN_DISC_SECTOR_DATA_BYTES);
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount - 1;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    }
}
