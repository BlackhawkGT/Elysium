#include "audio_sequence_commands.h"
#include "audio_voice_parameters.h"

/* 0x80021D38 */
int ReadSequenceLoopControl(AudioState *context, struct StreamCommandVoice *voice)
{
    int delay;
    voice->parameterNumber = *voice->command++;
    delay = ReadSequenceValue(&voice->command);
    if (voice->parameterNumber == SEQUENCE_LOOP_END) {
        signed char phase = 1;
        if (delay)
            phase = 2;
        voice->loopPhase = phase;
    }
    return delay;
}

/* 0x80021D9C */
int SetSequenceSampleSource(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    SoundBankRecord *bank = &g_soundBankRecords[voice->priority & 0xF];
    SampleBankRecord *sources;
    track->sourceIndex = *voice->command++;
    sources = bank->data;
    track->source = &sources[track->sourceIndex];
    track->sourceVolume = (bank->volume * track->source->volume) / AUDIO_MAX_VOLUME;
    return ReadSequenceValue(&voice->command);
}

/* 0x80022030 */
int SkipSequenceEvent(AudioState *context, struct StreamCommandVoice *voice, StreamCommandTrack *track)
{
    return ReadSequenceValue(&voice->command);
}

/* 0x8002214C */
int FindFarthestSoundVoice(void)
{
    SoundVoice *voice = g_soundVoices;
    int distance = 1;
    int selected = 0xFF;
    int count = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
    int index = 0;
    if (count > 0)
        do {
            int current = voice->distance;
            if (current >= distance) {
                distance = current;
                selected = index;
            }
            ++index;
            ++voice;
        } while (index < count);
    return selected;
}

/* 0x80022050 */
int ReadSequenceValue(const uint8_t **position)
{
    const uint8_t *data = *position;
    uint8_t byte = data[0];
    uint32_t value;
    *position = data + 1;
    value = byte & 0x7F;
    if (!(byte & 0x80))
        return value;
    value <<= 7;
    byte = data[1];
    *position = data + 2;
    value |= byte & 0x7F;
    if (!(byte & 0x80))
        return value;
    value <<= 7;
    byte = data[2];
    *position = data + 3;
    value |= byte & 0x7F;
    if (!(byte & 0x80))
        return value;
    value <<= 7;
    byte = data[3];
    *position = data + 4;
    return value | (byte & 0x7F);
}

/* 0x80021CCC */
int ReadSequenceLoopCount(AudioState *context, struct StreamCommandVoice *voice)
{
    int delay = 1;
    if (voice->parameterNumber == SEQUENCE_LOOP_COUNT) {
        voice->loopCount = *voice->command++;
        voice->loopForever = (voice->loopCount + 1) & 0x180;
        delay = ReadSequenceValue(&voice->command);
        voice->loopStart = voice->command;
    }
    return delay;
}
