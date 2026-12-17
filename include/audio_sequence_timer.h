#ifndef MML2_AUDIO_SEQUENCE_TIMER_H
#define MML2_AUDIO_SEQUENCE_TIMER_H

#include "ps1_libspu.h"
#include "audio_sequence_events.h"
#include "audio_sequence_levels.h"
#include "audio_sequence_engine.h"
#include "audio_voice_parameters.h"
#include "audio_reverb.h"
#include "main_resource_selection.h"

#define SEQUENCE_TIMER_STEP 2400000

typedef int (*SequenceEventReader)(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);

typedef struct SequenceHardwareVoices {
    uint8_t keys[16];
    int16_t envelopes[16];
} SequenceHardwareVoices;

extern SequenceEventReader g_sequenceEventReaders[];
extern SequenceHardwareVoices g_sequenceHardwareVoices;

void ApplySequenceEvents(struct StreamCommandVoice *voice, unsigned int count);
void UpdateSequencePlayback(void);

#endif
