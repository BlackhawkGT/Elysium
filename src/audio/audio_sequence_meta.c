#include "ps1_libspu.h"
#include "audio_sequence_timer.h"
#include "audio_data.h"
#include "audio_initialize_data.h"
#include "main_resource_selection.h"

/* 0x80021ED8 */
int ReadSequenceMetaEvent(AudioState *context, struct StreamCommandVoice *voice, int status)
{
    if (status == 0xFF) {
        const uint8_t *data = voice->command;
        switch (*data) {
            case SEQUENCE_END_TRACK:
                if (data[1] == 0) {
                    if (voice->loopPhase == 1 && (voice->loopCount | voice->loopForever)) {
                        voice->loopPhase = 2;
                    } else if (voice->mode == 0) {
                        g_playingStreamChannels &= ~(1u << voice->channel);
                        StopSequenceChannelVoices(voice->channel);
                        return 0x7F;
                    } else {
                        voice->command = voice->commandStart;
                    }
                }
                break;
            case SEQUENCE_SET_TEMPO: {
                uint32_t tempo;
                uint32_t high;
                uint32_t middle;
                uint32_t low;
                voice->command = data + 1;
                high = data[1];
                voice->command = data + 2;
                middle = data[2];
                voice->command = data + 3;
                low = data[3];
                tempo = (((high << 16) | (middle << 8) | low) * 1000u) / voice->ticksPerBeat;
                voice->command = data + 4;
                voice->tickLength = tempo;
                voice->tickTimer = tempo;
                return ReadSequenceValue(&voice->command);
            }
        }
    }
    return 0;
}

/* 0x80021278 */
void StopSequenceChannelVoices(unsigned int channel)
{
    SoundVoice *voice;
    uint32_t voices;
    unsigned int index;
    if (g_audioChannelFades[channel].active) {
        g_audioChannelFades[channel].active = 0;
        g_audioFadeStatus |= 1u << channel;
    }
    voice = g_soundVoices;
    voices = 0;
    for (index = 0; index < AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7); ++voice, ++index) {
        if (voice->streamChannel == channel) {
            voices |= 1u << index;
            voice->key.fields.active = 0;
            voice->distance = 0;
        }
    }
    SpuSetKey(0, voices);
    g_audioState.channelLevels[channel] = 0;
}

/* 0x80021368 */
void UpdateSequencePlayback(void)
{
    AudioState *context = &g_audioState;
    struct StreamCommandVoice *voice;
    StreamCommandTrack *track;
    SoundVoice *soundVoice;
    struct ChannelFade *fade;
    uint32_t playing;
    uint32_t changed;
    uint32_t keyOn;
    int channel;
    int i;
    int status;
    int delta;
    int32_t left;
    int32_t right;

    playing = g_playingStreamChannels;
    if (context->sequenceKeyOn != 0) {
        SpuSetKey(1, context->sequenceKeyOn);
        SpuSetReverbVoice(1, context->sequenceReverbOn);
    }
    context->sequenceKeyOn = 0;
    context->sequenceKeyOff = 0;
    context->sequenceReverbOn = 0;
    context->sequenceReverbOff = 0;
    channel = changed = 0;
    voice = g_streamChannels;
    for (; playing != 0; channel++) {
        if (!(playing & 1)) {
            voice++;
            playing >>= 1;
            continue;
        }
        changed |= 1 << channel;
        voice->eventTimer -= SEQUENCE_TIMER_STEP;
        voice->tickTimer -= SEQUENCE_TIMER_STEP;
        if (voice->tickTimer <= 0) {
            changed |= 1 << (channel + 4);
            voice->tickTimer = voice->tickLength;
        }
        if (voice->eventTimer <= 0) {
            SpuRGetAllKeysStatus(0, AUDIO_FIRST_LOOPING_VOICE - 1 - (g_audioState.playbackFlags >> 7),
                                 (char *)g_sequenceHardwareVoices.keys);
            i = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
            while (i-- != 0U) {
                SpuGetVoiceEnvelope(i, &g_sequenceHardwareVoices.envelopes[i]);
            }
            ApplySequenceEvents(voice, voice->eventCount);
            voice->eventTimer = voice->nextEventDelay;
            voice->nextEventDelay = 0;
            voice->eventCursor.whole = 0;
            voice->eventCount = 0;
            do {
                status = *voice->command;
                if ((status & 0xf0) == 0xf0) {
                    voice->command++;
                    delta = ReadSequenceMetaEvent(context, voice, status);
                } else {
                    if (status & 0x80) {
                        track = &voice->tracks[status & 0xf];
                        voice->command++;
                        voice->trackIndex = status & 0xf;
                        voice->lastEvent = status;
                    } else {
                        status = voice->lastEvent;
                        track = &voice->tracks[voice->trackIndex];
                    }
                    delta = g_sequenceEventReaders[(status >> 4) - 8](context, voice, track);
                }
                if (voice->loopPhase == 2) {
                    voice->loopCount = (voice->loopCount | voice->loopForever) - 1;
                    if (voice->loopCount != 0xff) {
                        voice->command = voice->loopStart;
                    }
                    voice->loopPhase = 0;
                }
            } while (delta == 0);
#if MML2_REGION_JP
            i = voice->tickLength / SEQUENCE_TIMER_STEP + (voice->tickLength % SEQUENCE_TIMER_STEP != 0);
#else
            i = voice->tickLength / SEQUENCE_TIMER_STEP;
#endif
            i *= voice->eventTimer;
            voice->nextEventDelay = delta;
            voice->eventTimer *= voice->tickLength;
            voice->eventCursor.bytes.index = 0;
            voice->eventCursor.bytes.batchSize = voice->eventCount / i + (voice->eventCount % i != 0);
        }
        if (voice->eventCount != 0) {
            PrepareSequenceEvents(voice, voice->eventCursor.bytes.index, voice->eventCursor.bytes.batchSize,
                                  voice->eventCount);
            voice->eventCursor.bytes.index += voice->eventCursor.bytes.batchSize;
        }
        voice++;
        playing >>= 1;
    }
    if (changed != 0) {
        SpuSetKey(0, context->sequenceKeyOff);
        SpuSetReverbVoice(0, context->sequenceReverbOff);
    }
    soundVoice = g_soundVoices;
    keyOn = context->sequenceKeyOn;
    for (i = 0; i < AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
         soundVoice->distance++, soundVoice++, i++) {
        if (soundVoice->key.fields.active != 0) {
            fade = &g_audioChannelFades[soundVoice->streamChannel];
            if ((changed & (0x10 << soundVoice->streamChannel)) != 0) {
                if (fade->active != 0) {
                    if ((keyOn & (1 << i)) == 0) {
                        left = right = context->channelLevels[fade->channel];
                        left = (soundVoice->leftLevel * left) >> 14;
                        right = (soundVoice->rightLevel * right) >> 14;
                        delta = context->musicVolume;
                        left = left * delta / AUDIO_MAX_VOLUME;
                        right = right * delta / AUDIO_MAX_VOLUME;
                        voice = &g_streamChannels[soundVoice->streamChannel];
                        if (voice->fadeTrackMask != 0) {
                            ApplySequenceTrackFade(voice, soundVoice->key.fields.active >> 4, &left, &right);
                        }
                        SpuSetVoiceVolume(i, left, right);
                    }
                }
            } else if (context->musicVolume != context->appliedMusicVolume) {
                if ((keyOn & (1 << i)) == 0) {
                    left = right = context->channelLevels[fade->channel];
                    left = (soundVoice->leftLevel * left) >> 14;
                    right = (soundVoice->rightLevel * right) >> 14;
                    delta = context->musicVolume;
                    left = left * delta / AUDIO_MAX_VOLUME;
                    right = right * delta / AUDIO_MAX_VOLUME;
                    voice = &g_streamChannels[soundVoice->streamChannel];
                    if (voice->fadeTrackMask != 0) {
                        ApplySequenceTrackFade(voice, soundVoice->key.fields.active >> 4, &left, &right);
                    }
                    SpuSetVoiceVolume(i, left, right);
                }
            }
        }
    }
}
