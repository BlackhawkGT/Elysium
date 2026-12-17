#ifndef MML2_MAIN_RESOURCE_RECORDS_H
#define MML2_MAIN_RESOURCE_RECORDS_H

#include "scalar_types.h"

typedef struct SoundDescription {
    uint8_t flags;
    uint8_t bank;
    uint8_t source;             /* the sample source in the bank, or the music's number */
    uint8_t channelAndPriority; /* a sound effect keeps its first sample in the high nibble instead */
    /* The low 5 bits; with 0x20 set, voiceMask shifted by them lists the voices to pick free ones from. Music from a
       multi-track file keeps its track number here instead. */
    uint8_t firstVoice;
    uint8_t voiceMask;
    uint8_t volumeAdjustment; /* 0x80 set makes it negative */
    uint8_t noteAdjustment;   /* 0x80 set makes it negative */
} SoundDescription;

extern SoundDescription g_soundsBelow80[];
extern SoundDescription g_soundsFrom80[];

const SoundDescription *LookupSound(int index);

#endif
