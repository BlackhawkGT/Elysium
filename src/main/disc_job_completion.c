#include "ps1_libspu.h"
#include "main_disc_sound_jobs.h"
#include "main_disc_music_jobs.h"
#include "main_tables.h"
#include "audio_sample_records.h"
#include "audio_shutdown.h"
#include "game_globals.h"
#include "game_functions.h"
#include "main_disc_buffers.h"
#include "main_resource_tables.h"

/* 0x8001BD14 */
void FinishAudioResourceTransfers(void)
{
    MainDiscSoundJob *sound;
    MainDiscMusicJob *music;
    SoundBankRecord *bank;
    SampleBankRecord *instrument;
    SoundSample *samples;
    SoundSample *sample;
    LoadedMusic *record;
    uint8_t *ready;
    uint32_t buffer;
    uint32_t sampleBase;
    uint32_t index;
    uint32_t i;
    uint32_t remaining;
    uint32_t jobs;

    sound = g_discSoundJobs;
    ready = g_discAudioJobsReady.ready.soundJobs;
    jobs = 1;
    do {
        if (*ready != 0) {
            buffer = MAIN_DISC_SOUND_HEADER_BUFFER_1;
            if (g_modelBufferIndex != 0) {
                buffer = MAIN_DISC_SOUND_HEADER_BUFFER_0;
            }
            CopyWords((uint8_t *)(buffer + sound->headerOffset), g_soundBanks[sound->bank].data,
                      sound->headerBytes >> 2);
            buffer = MAIN_DISC_SOUND_SAMPLE_BUFFER_ADDRESS;
            buffer += sound->sampleOffset;
            SpuIsTransferCompleted(1);
            SpuSetTransferStartAddr(sound->spuAddress);
            SpuWrite((uint8_t *)buffer, sound->sampleBytes);
            SpuIsTransferCompleted(1);
            index = sound->bank;
            bank = &g_soundBanks[index];
            bank->instrumentCount = sound->instrumentCount;
            bank->tag = sound->tag;
            bank->volume = sound->volume;
            bank->mode = sound->mode;
            instrument = bank->data;
            samples = (SoundSample *)(instrument + sound->instrumentCount);
            sampleBase = g_soundBankSpuAddresses[index];
            for (i = 0; i < sound->instrumentCount; i++) {
                instrument->samples = samples + i * SAMPLES_PER_INSTRUMENT;
                sample = instrument->samples;
                remaining = SAMPLES_PER_INSTRUMENT - 1;
                do {
                    sample->address += sampleBase;
                    sample++;
                } while (remaining-- > 0);
                instrument++;
            }
            *ready = 0;
        }
        sound++;
        ready++;
    } while (jobs-- > 0);
    /* ready has moved on to the music loads' ready values. */
    music = g_discMusicJobs;
    jobs = 1;
    do {
        if (*ready != 0) {
            buffer = MAIN_DISC_MODEL_BUFFER_1;
            if (g_modelBufferIndex != 0) {
                buffer = MAIN_DISC_MODEL_BUFFER_0;
            }
            CopyWords((uint8_t *)(buffer + music->bufferOffset), music->destination, music->sizeBytes >> 2);
            record = &g_loadedMusic[music->slot];
            record->musicId = music->musicId;
            record->trackCount = music->trackCount;
            record->address = (uint32_t)music->destination;
            *ready = 0;
        }
        music++;
        ready++;
    } while (jobs-- > 0);
}
