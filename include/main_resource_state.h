#ifndef MML2_MAIN_RESOURCE_STATE_H
#define MML2_MAIN_RESOURCE_STATE_H

#include "audio_state.h"
#include "audio_initialize_data.h"
#include "main_resource_release.h"

extern uint32_t g_playingLoopingSounds;
extern uint32_t g_keepLoopingSounds;

int ResetSequenceChannelActivity(AudioState *callbackSelf);

#endif
