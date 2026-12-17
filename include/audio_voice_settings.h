#ifndef MML2_AUDIO_VOICE_SETTINGS_H
#define MML2_AUDIO_VOICE_SETTINGS_H

#include "ps1_libspu.h"
#include "scalar_types.h"

typedef SpuVoiceAttr AudioVoiceSettings;

typedef SpuLVoiceAttr AudioVoiceUpdate;

#define AUDIO_VOICE_PITCH 0x010u
#define AUDIO_VOICE_ADDRESS 0x080u
#define AUDIO_VOICE_ADSR1 0x20000u
#define AUDIO_VOICE_ADSR2 0x40000u
#define AUDIO_VOICE_VOLUME 0x003u
#define AUDIO_VOICE_VOLUME_MODE 0x00Cu

#endif
