#include "audio_sample_records.h"
#include "audio_state.h"

/* 0x8001F554 */
SoundSample *GetSoundSampleRecord(int bank, int sample, const SampleBankRecord *banks)
{
    SoundSample *records = banks[bank].samples;
    return &records[sample];
}

/* 0x8001F514 */
SoundSample *SetSoundVoiceSample(SoundVoice *voice, SampleBankRecord *banks)
{
    voice->source = &banks[voice->key.fields.sourceIndex];
    voice->sample = banks[voice->key.fields.sourceIndex].samples;
    voice->sample += voice->key.fields.sampleIndex;
    return voice->sample;
}
