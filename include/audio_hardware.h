#ifndef MML2_AUDIO_HARDWARE_H
#define MML2_AUDIO_HARDWARE_H

#include "ps1_libspu.h"
#include "scalar_types.h"

typedef SpuCommonAttr AudioCommonSettings;

#define AUDIO_COMMON_MASTER_VOLUME 3u
#define AUDIO_COMMON_MASTER_MODE 0x00Cu
#define AUDIO_COMMON_CD_VOLUME 192u
#define AUDIO_COMMON_CD_MIX 0x200u

void InitializeAudioState(void);
void InitializeAudioHardware(void);
void SetSoundVoiceVolumeMode(unsigned int voices, int mode);
void InitializeAudioTimer(void);

#endif
