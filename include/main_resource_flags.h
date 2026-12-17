#ifndef MML2_MAIN_RESOURCE_FLAGS_H
#define MML2_MAIN_RESOURCE_FLAGS_H

#include "scalar_types.h"

#define AUDIO_SOUND_VOICE_COUNT 24

extern uint8_t g_soundVoiceStatus[AUDIO_SOUND_VOICE_COUNT];

uint32_t GetAvailableSoundVoices(uint32_t flags);

#endif
