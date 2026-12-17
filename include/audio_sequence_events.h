#ifndef MML2_AUDIO_SEQUENCE_EVENTS_H
#define MML2_AUDIO_SEQUENCE_EVENTS_H

#include "audio_sequence_commands.h"

#define SEQUENCE_EVENTS_PER_CHANNEL 32
#define SEQUENCE_NOTE_EVENT 0
#define SEQUENCE_PITCH_EVENT 1
#define SEQUENCE_VOLUME_EVENT 2
#define SEQUENCE_END_TRACK 0x2F
#define SEQUENCE_SET_TEMPO 0x51

#define MIDI_DATA_ENTRY 6
#define MIDI_VOLUME 7
#define MIDI_PAN 10
#define MIDI_EXPRESSION 11
#define MIDI_SUSTAIN 64
#define MIDI_REVERB 91
#define MIDI_PARAMETER_LOW 98
#define MIDI_PARAMETER_HIGH 99
#define MIDI_REGISTERED_PARAMETER_LOW 100
#define MIDI_REGISTERED_PARAMETER_HIGH 101
#define MIDI_RESET_CONTROLLERS 121

typedef struct SequenceEvent {
    uint8_t trackIndex;
    uint8_t kind;
    uint16_t pitch;
    uint8_t sourceIndex;
    uint8_t sampleIndex;
    uint8_t note;
    uint8_t velocity;
    StreamCommandTrack *track;
    SoundSample *sample;
    int16_t volume;
    int16_t pan;
} SequenceEvent;

extern SequenceEvent g_sequenceEvents[2][SEQUENCE_EVENTS_PER_CHANNEL];
int ReadSequencePitchBend(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);

int ReadSequenceNoteOff(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);
int ReadSequenceNoteOn(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);
int ReadSequenceControl(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track);

void StopSequenceChannelVoices(unsigned int channel);
int ReadSequenceMetaEvent(AudioState *context, struct StreamCommandVoice *voice, int status);

void PrepareSequenceEvents(struct StreamCommandVoice *voice, unsigned int index, unsigned int count, unsigned int end);

#endif
