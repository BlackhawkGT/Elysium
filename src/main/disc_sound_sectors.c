#include "ps1_libspu.h"
#include "main_disc_sound_jobs.h"
#include "audio_shutdown.h"
#include "main_tables.h"
#include "audio_sample_records.h"

/* The disc request at 0x80096910, as a sound bank transfer uses it. */
typedef struct MainDiscSoundTransfer {
    MainDiscControl control;
    uint8_t _04[8];
    uint8_t *destination;
    uint32_t remainingBytes;
    uint8_t _14[4];
    uint16_t bank;
    uint16_t tag;
    uint32_t spuAddress;
    uint32_t headerBytes;
    uint32_t sampleBytes;
    uint16_t instrumentCount;
    uint8_t volume;
    uint8_t mode;
    uint8_t _2C[16];
    uint16_t blockBytes;
    uint8_t _3E[20];
    uint8_t skipSector;
    uint8_t _53[21];
} MainDiscSoundTransfer;

void ProcessDiscSoundSector(MainDiscSoundTransfer *state, const uint8_t *source);

/* 0x800186CC */
void BeginDiscSoundSector(MainDiscSoundTransfer *state, const MainDiscSoundSector *sector)
{
    uint16_t bank;
    uint32_t tag;
    const uint8_t *source;

    state->skipSector = 0;
    state->tag = sector->tag;
    bank = sector->bank;
    state->bank = bank;
    tag = state->tag;
    state->spuAddress = g_soundBankSpuAddresses[bank] + sector->spuOffset;
    state->headerBytes = sector->headerBytes;
    state->sampleBytes = sector->sampleBytes;
    state->instrumentCount = sector->instrumentCount;
    state->volume = sector->volume;
    state->mode = sector->mode;
    if (tag == 0 || g_soundBanks[state->bank].tag != tag) {
        state->destination = g_soundBanks[state->bank].data;
        SpuIsTransferCompleted(1);
        source = sector->data;
        SpuSetTransferStartAddr(state->spuAddress);
        state->blockBytes = MAIN_DISC_SECTOR_DATA_BYTES;
    } else {
        state->skipSector = 1;
        state->remainingBytes = sector->sectorCount;
        source = (const uint8_t *)sector;
    }
    ProcessDiscSoundSector(state, source);
}

/* 0x800197A0 */
void ProcessDiscSoundSector(MainDiscSoundTransfer *state, const uint8_t *source)
{
    uint32_t i;
    uint32_t sampleBase;
    SampleBankRecord *instrument;
    SoundSample *samples;
    SoundSample *sample;
    uint32_t remaining;
    if (state->skipSector != 0) {
        if (--state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else if (state->control.bytes.headerCopied == 0) {
        if (state->blockBytes < state->headerBytes) {
            Copy16ByteUnits(source, state->destination, state->blockBytes >> 4);
            state->destination += state->blockBytes;
            state->headerBytes -= state->blockBytes;
            state->blockBytes = MAIN_DISC_SECTOR_BYTES;
        } else {
            for (i = 0; i < state->headerBytes; i++) {
                *state->destination++ = *source++;
            }
            state->control.bytes.headerCopied = 1;
        }
    } else {
        SpuIsTransferCompleted(AUDIO_WAIT_FOR_TRANSFER);
        if (state->sampleBytes > MAIN_DISC_SECTOR_BYTES) {
            SpuWritePartly((unsigned char *)source, MAIN_DISC_SECTOR_BYTES);
            state->spuAddress += MAIN_DISC_SECTOR_BYTES;
            state->sampleBytes -= MAIN_DISC_SECTOR_BYTES;
        } else {
            SpuWritePartly((unsigned char *)source, state->sampleBytes);
            g_soundBanks[state->bank].instrumentCount = state->instrumentCount;
            g_soundBanks[state->bank].tag = state->tag;
            g_soundBanks[state->bank].volume = state->volume;
            g_soundBanks[state->bank].mode = state->mode;
            instrument = g_soundBanks[state->bank].data;
            sampleBase = g_soundBankSpuAddresses[state->bank];
            /* The samples follow the instrument table, and their addresses are turned into sound RAM addresses. */
            samples = (SoundSample *)(instrument + state->instrumentCount);
            for (i = 0; i < state->instrumentCount; i++) {
                instrument->samples = samples + i * SAMPLES_PER_INSTRUMENT;
                sample = instrument->samples;
                remaining = SAMPLES_PER_INSTRUMENT - 1;
                do {
                    sample->address += sampleBase;
                    sample++;
                } while (remaining-- > 0);
                instrument++;
            }
            state->control.bytes.sectorActive = 0;
        }
    }
}
