#ifndef MML2_AUDIO_SEQUENCE_COMMANDS_H
#define MML2_AUDIO_SEQUENCE_COMMANDS_H

#include "audio_sequence_engine.h"

int ReadSequenceValue(const uint8_t **position);
int FindFarthestSoundVoice(void);
int FindMatchingSoundVoice(int streamChannel, int source, int sample, int note);
uint32_t SelectSequenceSamples(const StreamCommandTrack *track);
int SkipSequenceEvent(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);
int ReadSequenceLoopCount(AudioState *context, struct StreamCommandVoice *voice);
int ReadSequenceLoopControl(AudioState *context, struct StreamCommandVoice *voice);
int SetSequenceSampleSource(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);

#define SEQUENCE_LOOP_COUNT 20
#define SEQUENCE_LOOP_END 0x1E

#endif
