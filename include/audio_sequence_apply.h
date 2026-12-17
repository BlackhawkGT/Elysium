#ifndef MML2_AUDIO_SEQUENCE_APPLY_H
#define MML2_AUDIO_SEQUENCE_APPLY_H

#include "audio_sequence_timer.h"
#include "audio_voice_settings.h"

/* The voice changes gathered for one SpuLSetVoiceAttr call, at the same fixed address in both versions. */
#define g_sequenceVoiceUpdates ((AudioVoiceUpdate *)FILE_MEMORY(0x801AE2C0))

extern uint32_t g_sequenceFreeVoiceWords[];
extern signed char g_sequenceVoiceVolumes[16];
extern uint8_t g_sequenceVoicePans[16];

#endif
