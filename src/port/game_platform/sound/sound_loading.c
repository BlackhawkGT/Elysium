/* What the PS1's loader does with the sound banks and music of a loaded file, and with those held back until
   FinishAudioResourceTransfers. A whole part is taken at once, and its samples go to the mixer (StoreSoundSamples). */
#include "game_platform/sound/sound_loading.h"

#include <string.h>

#include "audio_sample_records.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_disc_buffers.h"
#include "main_disc_music_jobs.h"
#include "main_disc_music_sectors.h"
#include "main_disc_sound_jobs.h"
#include "main_resource_tables.h"
#include "main_tables.h"

void StoreSoundSamples(uint32_t address, const void *samples, uint32_t bytes);

/* Where the next held-back bank's table and samples and the next held-back music go in their buffers (the PS1 keeps
   them in g_discReadState) */
static uint32_t s_soundHeaderOffset, s_soundSampleOffset, s_musicOffset;

#define SAMPLES_PER_INSTRUMENT 16

/* A checksum (FNV-1a) of the bytes each bank place last took from a disc and of each held-back bank, so a reload
   from the other version's disc leaves alone a bank that is the same on both */
static uint32_t s_placeContents[5], s_heldContents[2];

static uint32_t contents_of(const uint8_t *data, uint32_t bytes)
{
    uint32_t sum = 2166136261u;
    while (bytes--) {
        sum = (sum ^ *data++) * 16777619u;
    }
    return sum;
}

static int first_free_place(const uint8_t *ready)
{
    return ready[0] == 0 ? 0 : ready[1] == 0 ? 1 : -1;
}

/* An instrument as the disc has it, before the bank's samples, with 4 bytes the PS1 fills with the samples' address */
typedef struct DiscInstrument {
    uint8_t sampleCount;
    uint8_t volume;
    uint8_t _02;
    uint8_t pan;
    uint32_t samples;
} DiscInstrument;

/* InitializeAudioState puts the bank places 4264 bytes apart, room for 13 instruments with their samples */
#define BANK_PLACE_BYTES 4264
#define INSTRUMENTS_PER_PLACE \
    (BANK_PLACE_BYTES / (sizeof(DiscInstrument) + SAMPLES_PER_INSTRUMENT * sizeof(SoundSample)))

/* The game reads a bank's instruments from these tables, which hold a whole address for each */
static SampleBankRecord s_instruments[5][INSTRUMENTS_PER_PLACE];
static uint8_t *s_bankPlaces[5];

/* The bank's bytes from the disc go to the place the game gave the bank, until set_bank points it at its table */
static uint8_t *bank_place(unsigned index)
{
    if (g_soundBanks[index].data != s_instruments[index]) {
        s_bankPlaces[index] = g_soundBanks[index].data;
    }
    return s_bankPlaces[index];
}

/* The bank's instruments point at their 16 samples after the disc's table, and the samples' places become places in
   sound memory */
static void place_samples(unsigned index, unsigned instruments)
{
    const DiscInstrument *disc = (const DiscInstrument *)bank_place(index);
    SoundSample *samples = (SoundSample *)(disc + instruments);
    const uint32_t bank_start = g_soundBankSpuAddresses[index];
    unsigned i, j;
    for (i = 0; i < instruments; i++) {
        SampleBankRecord *instrument = &s_instruments[index][i];
        instrument->sampleCount = disc[i].sampleCount;
        instrument->volume = disc[i].volume;
        instrument->_02 = disc[i]._02;
        instrument->pan = disc[i].pan;
        instrument->samples = samples + i * SAMPLES_PER_INSTRUMENT;
        for (j = 0; j < SAMPLES_PER_INSTRUMENT; j++) {
            instrument->samples[j].address += bank_start;
        }
    }
    g_soundBanks[index].data = s_instruments[index];
}

static void set_bank(unsigned index, uint32_t tag, unsigned instruments, uint8_t volume, uint8_t mode)
{
    SoundBankRecord *bank = &g_soundBanks[index];
    bank->instrumentCount = (uint8_t)instruments;
    bank->tag = (uint8_t)tag;
    bank->volume = volume;
    bank->mode = mode;
    place_samples(index, instruments);
}

/* As BeginDiscSoundSector and ProcessDiscSoundSector load it, skipped when the bank already has the part's tag */
static void load_bank(const MainDiscSoundSector *part, const uint8_t *data)
{
    const unsigned index = part->bank;
    const uint32_t tag = part->tag;
    if (tag != 0 && g_soundBanks[index].tag == tag) {
        return;
    }
    memcpy(bank_place(index), data, part->headerBytes);
    StoreSoundSamples(g_soundBankSpuAddresses[index] + part->spuOffset, data + part->headerBytes, part->sampleBytes);
    set_bank(index, tag, part->instrumentCount, part->volume, part->mode);
    s_placeContents[index] = contents_of(data, part->headerBytes + part->sampleBytes);
}

/* As BeginDiscSoundJobSector and ProcessDiscSoundJobSector hold it back */
static void hold_bank(const MainDiscSoundSector *part, const uint8_t *data)
{
    const int index = first_free_place(g_discAudioJobsReady.ready.soundJobs);
    MainDiscSoundJob *held;
    uint8_t *headers;
    if (index < 0) {
        return;
    }
    held = &g_discSoundJobs[index];
    held->tag = part->tag;
    held->bank = part->bank;
    held->spuAddress = g_soundBankSpuAddresses[held->bank] + part->spuOffset;
    held->headerBytes = part->headerBytes;
    held->sampleBytes = part->sampleBytes;
    held->instrumentCount = part->instrumentCount;
    held->volume = part->volume;
    held->mode = part->mode;
    if (held->tag != 0 && g_soundBanks[held->bank].tag == held->tag) {
        return;
    }
    headers = (uint8_t *)(g_modelBufferIndex != 0 ? MAIN_DISC_SOUND_HEADER_BUFFER_0 : MAIN_DISC_SOUND_HEADER_BUFFER_1);
    memcpy(headers + s_soundHeaderOffset, data, held->headerBytes);
    memcpy((uint8_t *)MAIN_DISC_SOUND_SAMPLE_BUFFER_ADDRESS + s_soundSampleOffset, data + held->headerBytes,
           held->sampleBytes);
    g_discAudioJobsReady.ready.soundJobs[index] = 1;
    s_heldContents[index] = contents_of(data, held->headerBytes + held->sampleBytes);
    held->headerOffset = s_soundHeaderOffset;
    held->sampleOffset = s_soundSampleOffset;
    s_soundHeaderOffset += held->headerBytes;
    s_soundSampleOffset += held->sampleBytes;
}

/* As BeginMultiTrackDiscMusicSector and its compressed form load it, skipped when that music is already loaded */
static void load_music(const MainDiscMusicSector *part, const uint8_t *data, uint32_t size)
{
    LoadedMusic *loaded = &g_loadedMusic[part->slot];
    uint8_t *destination = (uint8_t *)(part->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS);
    if (loaded->musicId == part->musicId && loaded->trackCount != 0) {
        return;
    }
    memcpy(destination, data, size);
    loaded->musicId = part->musicId;
    loaded->trackCount = part->trackCount;
    loaded->address = (uintptr_t)destination;
}

/* As BeginBufferedDiscMusicJobSector and BeginCompressedBufferedDiscMusicJobSector hold it back. The held-back
   music keeps the size in 16 bits. */
static void hold_music(const MainDiscMusicSector *part, const uint8_t *data, uint32_t size, int compressed)
{
    const int index = first_free_place(g_discAudioJobsReady.ready.musicJobs);
    MainDiscMusicJob *held;
    uint8_t *buffer;
    if (index < 0) {
        return;
    }
    held = &g_discMusicJobs[index];
    held->slot = part->slot;
    held->musicId = (uint8_t)part->musicId;
    held->destination = (uint8_t *)(part->destination + MAIN_DISC_MUSIC_BUFFER_ADDRESS);
    held->trackCount = (uint8_t)part->trackCount;
    if (compressed) {
        held->sizeBytes = (uint16_t)part->sizeBytes;
    }
    if (g_loadedMusic[part->slot].musicId == part->musicId && g_loadedMusic[part->slot].trackCount != 0) {
        return;
    }
    if (!compressed) {
        held->sizeBytes = (uint16_t)part->sizeBytes;
    }
    buffer = (uint8_t *)(g_modelBufferIndex != 0 ? MAIN_DISC_MODEL_BUFFER_0 : MAIN_DISC_MODEL_BUFFER_1);
    memcpy(buffer + s_musicOffset, data, size);
    g_discAudioJobsReady.ready.musicJobs[index] = 1;
    held->bufferOffset = s_musicOffset;
    s_musicOffset += held->sizeBytes;
}

unsigned SoundBankPlace(const uint8_t *header)
{
    return ((const MainDiscSoundSector *)header)->bank;
}

void ReloadSoundBank(const uint8_t *header, const uint8_t *data)
{
    const MainDiscSoundSector *part = (const MainDiscSoundSector *)header;
    const unsigned index = part->bank;
    const uint32_t contents = contents_of(data, part->headerBytes + part->sampleBytes);
    if ((part->tag != 0 && g_soundBanks[index].tag != part->tag) || s_placeContents[index] == contents) {
        return;
    }
    memcpy(bank_place(index), data, part->headerBytes);
    StoreSoundSamples(g_soundBankSpuAddresses[index] + part->spuOffset, data + part->headerBytes, part->sampleBytes);
    set_bank(index, part->tag, part->instrumentCount, part->volume, part->mode);
    s_placeContents[index] = contents;
}

void BeginSoundFileRead(void)
{
    s_soundHeaderOffset = s_soundSampleOffset = s_musicOffset = 0;
    g_discAudioJobsReady.word = 0;
}

void LoadSoundPart(uint32_t type, const uint8_t *header, const uint8_t *data, uint32_t size)
{
    switch (type) {
    case 5:
        load_bank((const MainDiscSoundSector *)header, data);
        break;
    case 8:
    case 9:
        load_music((const MainDiscMusicSector *)header, data, size);
        break;
    case 14:
        hold_bank((const MainDiscSoundSector *)header, data);
        break;
    case 15:
    case 16:
        hold_music((const MainDiscMusicSector *)header, data, size, type == 16);
        break;
    }
}

/* PS1 - US 0x8001BD14 */
void FinishAudioResourceTransfers(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        const MainDiscSoundJob *sound = &g_discSoundJobs[i];
        const uint8_t *headers;
        if (!g_discAudioJobsReady.ready.soundJobs[i]) {
            continue;
        }
        headers = (const uint8_t *)(g_modelBufferIndex != 0 ? MAIN_DISC_SOUND_HEADER_BUFFER_0
                                                             : MAIN_DISC_SOUND_HEADER_BUFFER_1);
        CopyWords(headers + sound->headerOffset, bank_place(sound->bank), sound->headerBytes >> 2);
        StoreSoundSamples(sound->spuAddress, (const uint8_t *)MAIN_DISC_SOUND_SAMPLE_BUFFER_ADDRESS + sound->sampleOffset,
                          sound->sampleBytes);
        set_bank(sound->bank, sound->tag, sound->instrumentCount, sound->volume, sound->mode);
        s_placeContents[sound->bank] = s_heldContents[i];
        g_discAudioJobsReady.ready.soundJobs[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        const MainDiscMusicJob *music = &g_discMusicJobs[i];
        const uint8_t *buffer;
        LoadedMusic *loaded;
        if (!g_discAudioJobsReady.ready.musicJobs[i]) {
            continue;
        }
        buffer = (const uint8_t *)(g_modelBufferIndex != 0 ? MAIN_DISC_MODEL_BUFFER_0 : MAIN_DISC_MODEL_BUFFER_1);
        CopyWords(buffer + music->bufferOffset, music->destination, music->sizeBytes >> 2);
        loaded = &g_loadedMusic[music->slot];
        loaded->musicId = music->musicId;
        loaded->trackCount = music->trackCount;
        loaded->address = (uintptr_t)music->destination;
        g_discAudioJobsReady.ready.musicJobs[i] = 0;
    }
}
