#ifndef MML2_AUDIO_INITIALIZE_DATA_H
#define MML2_AUDIO_INITIALIZE_DATA_H

#include "audio_data.h"
#include "audio_sample_records.h"
#include "main_commands.h"
#include "main_resource_tables.h"

typedef struct LoopingSound {
    uint8_t active;
    uint8_t channel;
    signed char parameter;
    signed char mode;
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t pitch;
} LoopingSound;

extern SoundVoice g_soundVoices[24];
extern LoopingSound g_loopingSounds[8];

#define g_soundBankRecords g_soundBanks

/* The five sound banks sit in fixed RAM, one after another. */
#define SOUND_BANK_BUFFER_ADDRESS FILE_MEMORY(0x8019C800u)
#define SOUND_BANK_BUFFER_SIZE 0x10A8

#endif
