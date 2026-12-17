#include "audio_sequence_engine.h"
#include "audio_functions.h"
#include "audio_queued_sound.h"
#include "main_resource_sound_dispatch.h"
#include "main_resource_state.h"
#include "state_tables.h"

int StartQueuedChannelFade(AudioState *context);

/* 0x8006AC0C */
IntHandler g_audioCommandActions[] = {
    AudioSequenceReturnZero, StartQueuedSound,        StartQueuedSoundByAddress,
    StartQueuedChannelFade,  StartQueuedLoopingSound, ResetSequenceChannelActivity,
    StartQueuedSound,
};
