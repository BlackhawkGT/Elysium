#ifndef MML2_AUDIO_VOICE_PARAMETERS_H
#define MML2_AUDIO_VOICE_PARAMETERS_H

#include "ps1_libspu.h"
#include "audio_sample_records.h"

#define g_monoSound (g_saveGameplayState.current.monoSound)

extern int32_t g_semitoneUpRatios[12];
extern int32_t g_semitoneDownRatios[12];

#define AUDIO_MAX_VOLUME 127
#define AUDIO_FULL_VOLUME 0x3FFF
#define AUDIO_PAN_CENTER 64

uint8_t ApplySoundVoiceParameters(SoundVoice *voice, int32_t channel);
uint8_t ApplySoundVoiceSample(SoundVoice *voice, int32_t channel);

int32_t CalculateSoundNotePitch(int32_t note);
void SetSoundVoiceVolumeAndPan(SoundVoice *voice, int16_t volume, int32_t pan);
void CalculateSoundPanLevels(int16_t *left, int16_t *right, int32_t volume, uint32_t pan);
int32_t SetSoundVoiceVolume(SoundVoice *voice, int16_t volume);

#include "save_state_views.h"

#endif
