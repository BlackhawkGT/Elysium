#ifndef MML2_AUDIO_SAMPLE_RECORDS_H
#define MML2_AUDIO_SAMPLE_RECORDS_H

#include "audio_state.h"

typedef struct SoundSample {
    uint32_t address;
    uint8_t priority;
    uint8_t reverb;
    uint8_t volume;
    uint8_t pan;
    uint8_t baseNote;
    uint8_t fineTune;
    uint8_t minimumNote;
    uint8_t maximumNote;
    uint8_t pitchBendDown;
    uint8_t pitchBendUp;
    uint16_t adsr1;
    uint16_t adsr2;
    uint16_t _12;
} SoundSample;

typedef struct SampleBankRecord {
    uint8_t sampleCount;
    uint8_t volume;
    uint8_t _02;
    uint8_t pan;
    SoundSample *samples;
} SampleBankRecord;

typedef union SoundVoiceKey {
    uint32_t whole;
    struct {
        uint8_t active;
        uint8_t sourceIndex;
        uint8_t sampleIndex;
        uint8_t note;
    } fields;
} SoundVoiceKey;

typedef struct SoundVoice {
    SoundVoiceKey key;
    uint8_t priority;
    uint8_t streamChannel;
    int16_t distance;
    int16_t leftLevel;
    int16_t rightLevel;
    SampleBankRecord *source;
    SoundSample *sample;
} SoundVoice;

SoundSample *SetSoundVoiceSample(SoundVoice *voice, SampleBankRecord *banks);
SoundSample *GetSoundSampleRecord(int bank, int sample, const SampleBankRecord *banks);

#define SAMPLES_PER_INSTRUMENT 16

#endif
