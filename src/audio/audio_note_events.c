#include "audio_sequence_events.h"

/* 0x80021910 */
int ReadSequenceNoteOff(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    const uint8_t *data = voice->command;
    int channel = voice->channel;
    int index = voice->eventCursor.bytes.index;
    uint8_t note = *data++;
    SequenceEvent *event = &g_sequenceEvents[channel][index];
    uint32_t samples;
    int sampleIndex;

    voice->command = data;
    track->note = note;
    (void)*voice->command++;
    samples = SelectSequenceSamples(track);
    sampleIndex = 0;
    while (samples) {
        if (samples & 1) {
            event->trackIndex = voice->trackIndex;
            event->kind = SEQUENCE_NOTE_EVENT;
            {
                uint8_t sourceIndex = track->sourceIndex;
                event->sampleIndex = sampleIndex;
                event->note = note;
                event->velocity = 0;
                event->sourceIndex = sourceIndex;
                event->track = track;
            }
            ++event;
            ++voice->eventCursor.bytes.index;
            ++voice->eventCount;
        }
        samples >>= 1;
        ++sampleIndex;
    }
    return ReadSequenceValue(&voice->command);
}

/* 0x80021A1C */
int ReadSequenceNoteOn(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    const uint8_t *data = voice->command;
    int channel = voice->channel;
    int index = voice->eventCursor.bytes.index;
    uint8_t note = *data++;
    SequenceEvent *event = &g_sequenceEvents[channel][index];
    uint32_t samples;
    int sampleIndex;
    uint8_t velocity;
    voice->command = data;
    track->note = note;
    velocity = *voice->command++;
    samples = SelectSequenceSamples(track);
    sampleIndex = 0;
    while (samples) {
        if (samples & 1) {
            event->trackIndex = voice->trackIndex;
            event->kind = SEQUENCE_NOTE_EVENT;
            {
                uint8_t sourceIndex = track->sourceIndex;
                event->sampleIndex = sampleIndex;
                event->note = note;
                event->velocity = velocity;
                event->sourceIndex = sourceIndex;
                event->track = track;
            }
            ++event;
            ++voice->eventCursor.bytes.index;
            ++voice->eventCount;
        }
        samples >>= 1;
        ++sampleIndex;
    }
    return ReadSequenceValue(&voice->command);
}

/* 0x80021B34 */
int ReadSequenceControl(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    const uint8_t *data = voice->command;
    int control = *data++;
    voice->command = data;
    switch (control) {
        case MIDI_DATA_ENTRY:
            return ReadSequenceLoopCount(context, voice);
        case MIDI_VOLUME:
            track->volume = voice->volumeOffset + *data;
            voice->command = data + 1;
            break;
        case MIDI_PAN:
            track->pan = *data;
            voice->command = data + 1;
            break;
        case MIDI_EXPRESSION: {
            SequenceEvent *event = &g_sequenceEvents[voice->channel][voice->eventCursor.bytes.index];
            event->trackIndex = voice->trackIndex;
            event->kind = SEQUENCE_VOLUME_EVENT;
            event->volume = *voice->command++;
            event->track = track;
            ++voice->eventCursor.bytes.index;
            ++voice->eventCount;
            break;
        }
        case MIDI_PARAMETER_HIGH:
            return ReadSequenceLoopControl(context, voice);
        case MIDI_SUSTAIN:
            voice->command = data + 1;
            break;
        case MIDI_REVERB:
            voice->command = data + 1;
            break;
        case MIDI_PARAMETER_LOW:
            voice->command = data + 1;
            break;
        case MIDI_REGISTERED_PARAMETER_LOW:
            voice->command = data + 1;
            break;
        case MIDI_REGISTERED_PARAMETER_HIGH:
            voice->command = data + 1;
            break;
        case MIDI_RESET_CONTROLLERS:
            voice->command = data + 1;
            break;
        default:
            break;
    }
    return ReadSequenceValue(&voice->command);
}
