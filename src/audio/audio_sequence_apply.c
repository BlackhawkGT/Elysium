#include "ps1_libspu.h"
#include "audio_voice_parameters.h"
#include "audio_sequence_apply.h"

/* 0x800224EC */
void ApplySequenceEvents(struct StreamCommandVoice *voice, unsigned int count)
{
    AudioVoiceUpdate *update = g_sequenceVoiceUpdates;
    AudioState *context = &g_audioState;
    SequenceEvent *event = g_sequenceEvents[voice->channel];
    unsigned int fadeTracks;
    uint8_t *freeVoice;
    unsigned int updateCount;
    uint32_t selectedVoices;
    int16_t level;
    int value;
    int16_t *channelLevel;
    uint8_t *hardware;
    uint32_t *clear;
    int left;
    int right;
    SoundVoice *sound;
    SoundSample *sample;
    uint32_t voiceBits;
    AudioVoiceSettings *settings;
    int voiceIndex;

    selectedVoices = 0;
    updateCount = 0;
    level = context->channelLevels[voice->channel];
    value = g_playingStreamChannels ^ (1 << voice->channel);
    channelLevel = context->channelLevels;

    for (; value; value = (uint32_t)value >> 1, channelLevel++) {
        if ((value & 1) && level < *channelLevel) {
            sound = g_soundVoices;
            voiceIndex = 0;
            voiceBits = 0;
            while (voiceBits < AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7)) {
                if (sound->streamChannel == voice->channel && sound->key.fields.active) {
                    voiceIndex |= 1 << voiceBits;
                    sound->key.fields.active = 0;
                }
                sound++;
                voiceBits++;
            }
            MuteSoundVoices(voiceIndex);
            context->sequenceKeyOff |= voiceIndex;
            return;
        }
    }
    clear = g_sequenceFreeVoiceWords;
    value = (AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7)) >> 2;
    while (value-- > 0U)
        *clear++ = -1;
    freeVoice = (uint8_t *)g_sequenceFreeVoiceWords;
    hardware = g_sequenceHardwareVoices.keys;
    for (value = 0; value < 16U - (g_audioState.playbackFlags >> 7); value++, hardware++) {
        if (!*hardware)
            *freeVoice++ = value;
    }
    freeVoice = (uint8_t *)g_sequenceFreeVoiceWords;
    fadeTracks = voice->fadeTrackMask;
    while (count-- > 0) {
        switch (event->kind) {
            case SEQUENCE_NOTE_EVENT:
                if (event->velocity && event->volume) {
                    uint32_t bit;
                    sample = event->sample;
                    voiceIndex = *freeVoice;
                    if ((signed char)*freeVoice < 0) {
                        sound = g_soundVoices;
                        value = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
                        voiceBits = selectedVoices;
                        voiceIndex = -1;
                        while (value) {
                            if (sample->priority > sound->priority ||
                                (sample->priority == sound->priority && ((int32_t)voiceBits < 0)) ||
                                voice->channel != sound->streamChannel) {
                                sound->priority = sample->priority;
                                voiceIndex = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7) - value;
                                selectedVoices |= 0x80000000U >> voiceIndex;
                                break;
                            }
                            sound++;
                            value--;
                            voiceBits <<= 1;
                        }
                        if (voiceIndex < 0) {
                            event++;
                            continue;
                        }
                    } else {
                        freeVoice++;
                    }
                    sound = &g_soundVoices[voiceIndex];
                    if (sound->key.fields.active)
                        context->sequenceKeyOff |= 1 << voiceIndex;
                    sound->key.fields.active = (event->trackIndex << 4) | 1;
                    sound->key.fields.sourceIndex = event->sourceIndex;
                    sound->key.fields.sampleIndex = event->sampleIndex;
                    sound->key.fields.note = event->note;
                    sound->streamChannel = voice->channel;
                    sound->distance = 0;
                    CalculateSoundPanLevels(&sound->leftLevel, &sound->rightLevel, event->volume, (uint16_t)event->pan);
                    left = sound->leftLevel;
                    right = sound->rightLevel;
                    g_sequenceVoiceVolumes[voiceIndex] = event->volume;
                    g_sequenceVoicePans[voiceIndex] = event->pan;
                    if (g_audioChannelFades[voice->channel].active) {
                        left = (left * level) >> 14;
                        right = (right * level) >> 14;
                    }
                    if (fadeTracks)
                        ApplySequenceTrackFade(voice, event->trackIndex, &left, &right);
                    value = context->musicVolume;
                    left = (uint32_t)(left * value) / AUDIO_MAX_VOLUME;
                    right = (uint32_t)(right * value) / AUDIO_MAX_VOLUME;
                    sound->sample = sample;
                    update->voiceNum = voiceIndex;
                    settings = &update->attr;
                    settings->mask = AUDIO_VOICE_VOLUME | AUDIO_VOICE_PITCH | AUDIO_VOICE_ADDRESS | AUDIO_VOICE_ADSR1 |
                                     AUDIO_VOICE_ADSR2;
                    settings->adsr1 = sample->adsr1;
                    settings->adsr2 = sample->adsr2;
                    settings->addr = sample->address;
                    settings->volume.left = left;
                    settings->volume.right = right;
                    settings->pitch = event->pitch;
                    update++;
                    updateCount++;
                    sound->priority = sample->priority;
                    bit = 1 << voiceIndex;
                    context->sequenceKeyOn |= bit;
                    context->sequenceKeyOff &= ~bit;
                    if (sample->reverb)
                        context->sequenceReverbOn |= bit;
                    else
                        context->sequenceReverbOff |= bit;
                } else {
                    voiceIndex =
                        FindMatchingSoundVoice(voice->channel, event->sourceIndex, event->sampleIndex, event->note);
                    if (voiceIndex >= 0) {
                        uint32_t bit = 1 << voiceIndex;
                        g_soundVoices[voiceIndex].key.fields.active = 0;
                        context->sequenceKeyOn &= ~bit;
                        context->sequenceKeyOff |= bit;
                    }
                }
                break;
            case SEQUENCE_PITCH_EVENT: {
                sound = g_soundVoices;
                voiceIndex = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
                voiceBits = (event->trackIndex << 4) | 1;
                while (voiceIndex) {
                    if (sound->key.fields.active == voiceBits) {
                        sample = sound->sample;
                        value = 0;
                        if (event->pitch < 8192)
                            value = -((8192 - event->pitch) * (sample->pitchBendDown << 7)) / 8191;
                        if (event->pitch > 8192)
                            value = ((event->pitch - 8192) * (sample->pitchBendUp << 7)) / 8191;
                        value += (sound->key.fields.note << 7) | sample->fineTune;
                        left = ((uint32_t)(value & 0x3F80) >> 7) - sample->baseNote;
                        right = value & 0x7F;
                        value = CalculateSoundNotePitch(left);
                        update->voiceNum = 16U - (g_audioState.playbackFlags >> 7) - voiceIndex;
                        settings = &update->attr;
                        settings->mask = AUDIO_VOICE_PITCH;
                        settings->pitch =
                            value + ((uint32_t)(right * (CalculateSoundNotePitch(left + 1) - value)) >> 7);
                        update++;
                        updateCount++;
                    }
                    voiceIndex--;
                    sound++;
                }
                break;
            }
            case SEQUENCE_VOLUME_EVENT: {
                signed char *volume;
                uint8_t *pan;
                sound = g_soundVoices;
                volume = g_sequenceVoiceVolumes;
                pan = g_sequenceVoicePans;
                voiceIndex = AUDIO_FIRST_LOOPING_VOICE - (g_audioState.playbackFlags >> 7);
                voiceBits = (event->trackIndex << 4) | 1;
                while (voiceIndex) {
                    if (sound->key.fields.active == voiceBits) {
                        CalculateSoundPanLevels(&sound->leftLevel, &sound->rightLevel,
                                                *volume * event->volume / AUDIO_MAX_VOLUME, *pan);
                        left = sound->leftLevel;
                        right = sound->rightLevel;
                        value = context->musicVolume;
                        left = (uint32_t)(left * value) / AUDIO_MAX_VOLUME;
                        right = (uint32_t)(right * value) / AUDIO_MAX_VOLUME;
                        if (g_audioChannelFades[voice->channel].active) {
                            left = (left * level) >> 14;
                            right = (right * level) >> 14;
                        }
                        if (fadeTracks)
                            ApplySequenceTrackFade(voice, event->trackIndex, &left, &right);
                        updateCount++;
                        update->voiceNum = 16U - (g_audioState.playbackFlags >> 7) - voiceIndex;
                        settings = &update->attr;
                        settings->mask = AUDIO_VOICE_VOLUME;
                        settings->volume.left = left;
                        settings->volume.right = right;
                        update++;
                    }
                    voiceIndex--;
                    sound++;
                    volume++;
                    pan++;
                }
                break;
            }
        }
        event++;
    }
    SpuLSetVoiceAttr(updateCount, g_sequenceVoiceUpdates);
}
