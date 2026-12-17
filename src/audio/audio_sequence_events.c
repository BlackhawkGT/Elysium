#include "audio_sequence_events.h"
#include "audio_voice_parameters.h"

/* 0x80021E2C */
int ReadSequencePitchBend(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    int channel = voice->channel;
    int index = voice->eventCursor.bytes.index;
    SequenceEvent *event;
    track->pitchBend = *voice->command++;
    track->pitchBend |= *voice->command++ << 7;
    event = &g_sequenceEvents[channel][index];
    {
        uint8_t trackIndex = voice->trackIndex;
        event->kind = SEQUENCE_PITCH_EVENT;
        event->track = track;
        event->trackIndex = trackIndex;
    }
    ++voice->eventCursor.bytes.index;
    ++voice->eventCount;
    return ReadSequenceValue(&voice->command);
}

/* 0x8002223C */
void PrepareSequenceEvents(struct StreamCommandVoice *voice, unsigned int index, unsigned int count, unsigned int end)
{
    SequenceEvent *event = &g_sequenceEvents[voice->channel][index];
    SampleBankRecord *banks = g_soundBankRecords[voice->priority & 0xF].data;

    for (; count-- > 0; index++, event++) {
        int note;
        uint32_t velocity;
        StreamCommandTrack *track;

        if (index >= end)
            break;
        note = event->note;
        track = event->track;
        velocity = event->velocity;
        switch (event->kind) {
            case SEQUENCE_NOTE_EVENT:
                if (velocity) {
                    SoundSample *sample = GetSoundSampleRecord(event->sourceIndex, event->sampleIndex, banks);
                    int volume = (int32_t)(track->sourceVolume * sample->volume * track->volume * velocity) /
                                 (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
                    int pan = banks[event->sourceIndex].pan;
                    int adjustment;
                    int pitch;
                    /* The sample's fine tune first, then the pitch of the whole note. */
                    uint32_t notePitch;

                    if (pan == AUDIO_PAN_CENTER) {
                        if (track->pan == AUDIO_PAN_CENTER)
                            pan = sample->pan;
                        else
                            pan = track->pan;
                    }
                    event->volume = volume;
                    event->pan = pan;
                    event->sample = sample;
                    adjustment = 0;
                    notePitch = sample->fineTune;
                    pitch = (note << 7) | notePitch;
                    if (track->pitchBend < 8192)
                        adjustment = -((8192 - track->pitchBend) * (sample->pitchBendDown << 7)) / 8191;
                    if (track->pitchBend > 8192)
                        adjustment = ((track->pitchBend - 8192) * (sample->pitchBendUp << 7)) / 8191;
                    pitch += adjustment;
                    note = ((uint32_t)(pitch & 0x3F80) >> 7) - sample->baseNote;
                    notePitch = CalculateSoundNotePitch(note);
                    event->pitch =
                        notePitch + (((pitch & 0x7F) * (CalculateSoundNotePitch(note + 1) - notePitch)) >> 7);
                }
                break;
            case SEQUENCE_PITCH_EVENT:
                event->pitch = track->pitchBend;
                break;
            /* Any event number above 1 compiles the same here. */
            case SEQUENCE_VOLUME_EVENT:
            default:
                break;
        }
    }
}
