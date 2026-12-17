#include "ps1_libspu.h"
#include "audio_voice_parameters.h"
#include "audio_data.h"

/* 0x8001F04C */
uint8_t ApplySoundVoiceParameters(SoundVoice *voice, int32_t channel)
{
    SoundSample *sample = voice->sample;
    int note = voice->key.fields.note - sample->baseNote;
    int frequency = CalculateSoundNotePitch(note);
    int value;
    int16_t left, right;
    uint32_t adsr1;
    uint32_t adsr2;
    value = CalculateSoundNotePitch(note + 1) - frequency;
    value = (sample->fineTune * value) >> 7;
    frequency += value;
    adsr1 = sample->adsr1;
    /* Both arms do the same thing, but the game still tests the bit. */
    if (adsr1 & 0x8000) {
        adsr2 = sample->adsr2;
    } else {
        adsr2 = sample->adsr2;
    }
    value = g_audioState.effectsVolume;
    left = (voice->leftLevel * value) / AUDIO_MAX_VOLUME;
    right = (voice->rightLevel * value) / AUDIO_MAX_VOLUME;
    SpuSetVoiceADSRAttr(channel, (adsr1 & 0x7F00) >> 8, (adsr1 & 0xF0) >> 4, (adsr2 & 0x1FC0) >> 6, adsr2 & 0x1F,
                        adsr1 & 0xF, adsr1 >> 15, adsr2 >> 15, (adsr2 & 0x20) >> 5);
    SpuSetVoiceStartAddr(channel, sample->address);
    SpuSetVoiceVolume(channel, left, right);
    SpuSetVoicePitch(channel, frequency);
    return sample->reverb;
}

/* 0x8001F350 */
void SetSoundVoiceVolumeAndPan(SoundVoice *voice, int16_t volume, int32_t pan)
{
    volume = (int32_t)((uint32_t)(volume * AUDIO_FULL_VOLUME) * (uint32_t)(int32_t)volume) /
             (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    pan -= AUDIO_PAN_CENTER;
    if (g_monoSound == 0) {
        voice->leftLevel = (uint32_t)(volume * (pan + AUDIO_PAN_CENTER)) >> 7;
        voice->rightLevel = (uint32_t)(volume * (AUDIO_PAN_CENTER - pan)) >> 7;
        return;
    }
    voice->leftLevel = volume;
    voice->rightLevel = volume;
}

/* 0x8001F3E0 */
void CalculateSoundPanLevels(int16_t *left, int16_t *right, int32_t volume, uint32_t pan)
{
    volume =
        (int32_t)(((uint32_t)volume * AUDIO_FULL_VOLUME) * (uint32_t)volume) / (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    *left = volume;
    *right = volume;
    if (g_monoSound == 0) {
        if (pan < AUDIO_PAN_CENTER)
            *right = (int32_t)((uint32_t)volume * (uint32_t)(int16_t)pan) >> 6;
        if (pan >= AUDIO_PAN_CENTER + 1u)
            *left = (int32_t)((uint32_t)volume * (uint32_t)(int16_t)(AUDIO_MAX_VOLUME - pan)) >> 6;
    }
}

/* 0x8001F1B4 */
uint8_t ApplySoundVoiceSample(SoundVoice *voice, int32_t channel)
{
    SoundSample *sample = voice->sample;
    uint32_t adsr1 = sample->adsr1;
    uint32_t adsr2 = sample->adsr2;
    SpuSetVoiceADSRAttr(channel, (adsr1 & 0x7F00) >> 8, (adsr1 & 0xF0) >> 4, (adsr2 & 0x1FC0) >> 6, adsr2 & 0x1F,
                        adsr1 & 0xF, adsr1 >> 15, adsr2 >> 15, (adsr2 & 0x20) >> 5);
    SpuSetVoiceStartAddr(channel, sample->address);
    return sample->reverb;
}

/* 0x8001F478 */
int32_t SetSoundVoiceVolume(SoundVoice *voice, int16_t volume)
{
    SoundSample *sample;
    int32_t level = (volume * voice->source->volume) / AUDIO_MAX_VOLUME;
    sample = voice->sample;
    level = (level * sample->volume) / AUDIO_MAX_VOLUME;
    SetSoundVoiceVolumeAndPan(voice, (int16_t)level, sample->pan);
    return level;
}
