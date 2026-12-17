#ifndef MML2_AUDIO_SEQUENCE_ENGINE_H
#define MML2_AUDIO_SEQUENCE_ENGINE_H

#include "ps1_libspu.h"
#include "audio_initialize_data.h"
#include "audio_channel_fade_updates.h"
#include "main_resource_flags.h"
#include "state_tables.h"

typedef void (*AudioFadeAction)(AudioState *context, struct ChannelFade *fade);

extern IntHandler g_audioCommandActions[];
extern AudioFadeAction g_audioFadeActions[];

#define AUDIO_FIRST_LOOPING_VOICE 16

void UpdateAudioSequenceEngine(void);

#endif
