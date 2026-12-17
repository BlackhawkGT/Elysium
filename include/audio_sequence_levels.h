#ifndef MML2_AUDIO_SEQUENCE_LEVELS_H
#define MML2_AUDIO_SEQUENCE_LEVELS_H

#include "audio_state.h"

void ApplySequenceTrackFade(const struct StreamCommandVoice *voice, int track, int32_t *left, int32_t *right);

#endif
