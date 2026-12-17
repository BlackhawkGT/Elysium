#include "audio_sequence_commands.h"

/* 0x800221AC */
int FindMatchingSoundVoice(int streamChannel, int source, int sample, int note)
{
    uint32_t key = ((uint32_t)note << 24) | ((uint32_t)sample << 16) | ((uint32_t)source << 8) | 1u;
    SoundVoice *voice = g_soundVoices;
    int remaining = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
    do {
        if ((voice->key.whole & ~0xFEu) == key && streamChannel == voice->streamChannel) {
            int index = AUDIO_FIRST_LOOPING_VOICE - remaining;
            return index - (g_audioState.playbackFlags >> 7);
        }
        --remaining;
        ++voice;
    } while (remaining);
    return -1;
}

/* 0x800220DC */
uint32_t SelectSequenceSamples(const StreamCommandTrack *track)
{
    uint32_t index;
    SampleBankRecord *source = track->source;
    SoundSample *sample = source->samples;
    uint32_t note = track->note;
    uint32_t selected = 0;
    for (index = 0; index < source->sampleCount; index++, sample++) {
        if (note >= sample->minimumNote && note <= sample->maximumNote)
            selected |= 1 << index;
    }
    return selected;
}
