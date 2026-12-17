#include "ps1_libspu.h"
#include "audio_channel_fade_updates.h"
#include "main_resource_sound_dispatch.h"
#include "main_resource_tables.h"
#include "audio_sequence_engine.h"
#include "audio_voice_parameters.h"
#include "audio_reverb.h"
#include "main_resource_selection.h"
#include "audio_voice_commands.h"
#include "main_resource_flags.h"
#include "audio_tagged_music.h"
#include "audio_functions.h"
#include "main_tables.h"
#include "main_command_queue.h"

uint8_t g_soundVoiceStatus[AUDIO_SOUND_VOICE_COUNT];

/* 0x8001DD44 */
/* Applies the command's volume and note adjustments and picks voices from the free channels. */
int ProcessSequenceCommand(AudioState *context, uint8_t *command, int source)
{
    struct VoiceCommand request;
    int count;
    unsigned int channel;
    uint32_t playing;

    request.source = command[2];
    request.sample = command[3] >> 4;
    request.priority = command[3] & 7;
    request.volumeAdjustment = command[6] & 0x3f;
    if (*(signed char *)&command[6] & 0x80)
        request.volumeAdjustment = -request.volumeAdjustment;
    request.noteAdjustment = command[7] & 0x1f;
    if (*(signed char *)&command[7] & 0x80)
        request.noteAdjustment = -request.noteAdjustment;
    request.bank = (uint8_t)source;
    request.distance = -1;
    if ((command[0] & 2) != 0) {
        request.mode = 0;
    } else {
        request.mode = context->commandRecord.tail.fields.mode;
        switch (request.mode) {
            case 2:
                request.distance =
                    TransformSequenceVector((uint32_t)context->commandRecord.pair8.position.x << 16,
                                            (uint32_t)context->commandRecord.pair8.position.y << 16,
                                            (uint32_t)(int16_t)context->commandRecord.tail.fields.value << 16);
                if (context->commandRecord.opcode != 4 && request.distance < 0)
                    return 0;
                break;
            case 3:
                request.distance = 0;
                break;
        }
    }
    /* The command encodes one through four voices. */
    count = ((command[0] & 0xc) >> 2) + 1;
    if (PlayOnSpareVoices(context, command, source, request.distance)) return 0; /* spare voices */
    if ((command[4] & 0x20) == 0) {
        request.channel = command[4] & 0x1f;
        while (count-- > 0U) {
            if (ClaimSoundVoice(&request, command[3]) == 0)
                StartSoundVoice(context, &request);
            request.sample++;
            request.channel++;
        }
    } else {
        channel = 16;
        playing = GetAvailableSoundVoices((uint32_t)command[5] << (command[4] & 0x1f));
        playing >>= channel;
        playing &= ~((AudioWords *)&context->keyOn)->words.hi;
        do {
            if ((playing & 1) && count != 0) {
                request.channel = (uint8_t)channel;
                StartSoundVoice(context, &request);
                request.sample++;
                count--;
            }
            channel++;
            playing >>= 1;
        } while (channel < AUDIO_SOUND_VOICE_COUNT);
    }
    return 0;
}

/* Queued SPU changes are applied after commands and channel fades. */
/* 0x8001D860 */
void UpdateAudioSequenceEngine(void)
{
    AudioState *context = &g_audioState;
    struct ChannelFade *fade;
    AudioCommand *command;
    SoundVoice *voice;
    unsigned int count;
    unsigned int channel;
    uint32_t playing;
    uint32_t pending;
    SpuRGetAllKeysStatus(0, AUDIO_SOUND_VOICE_COUNT - 1, (char *)g_soundVoiceStatus);
    BeginSpareSoundUpdate(); /* spare voices */
    context->keyOn = 0;
    context->keyOff = 0;
    context->reverbOn = 0;
    context->reverbOff = 0;
    command = g_audioCommandQueue;
    while (command->opcode) {
        context->commandRecord.opcode = command->opcode;
        context->commandRecord.argument = command->argument;
        context->commandRecord.volumeOffset.words.lo = command->volumeOffset.words.lo;
        context->commandRecord.volumeOffset.words.hi = command->volumeOffset.words.hi;
        context->commandRecord.pair8.whole = command->pair8.whole;
        context->commandRecord.tail.whole = command->tail.whole;
        ShiftAudioCommandQueue();
        if (g_audioCommandActions[context->commandRecord.opcode](context))
            break;
    }
    if (g_playingLoopingSounds)
        UpdateSequenceChannels(context);
    fade = g_audioChannelFades;
    count = 0;
    do {
        if (fade->active)
            g_audioFadeActions[fade->control.bytes.kind](context, fade);
        ++count;
        ++fade;
    } while (count < 6);
    if (context->keyOff)
        SpuSetKey(0, context->keyOff);
    if (context->reverbOff)
        SpuSetReverbVoice(0, context->reverbOff);
    playing = g_playingLoopingSounds;
    channel = AUDIO_FIRST_LOOPING_VOICE;
    if (context->playbackFlags & AUDIO_EXTRA_LOOPING_VOICE) {
        channel = AUDIO_FIRST_LOOPING_VOICE - 1;
        playing >>= 1;
    }
    voice = &g_soundVoices[channel];
    count = channel;
    pending = context->keyOn >> count;
    while (count < AUDIO_SOUND_VOICE_COUNT) {
        if (pending & 1) {
            if ((int32_t)playing >= 0)
                ApplySoundVoiceParameters(voice, count);
            else
                ApplySoundVoiceSample(voice, count);
        }
        pending >>= 1;
        playing <<= 1;
        ++count;
        ++voice;
    }
    if (context->keyOn)
        SpuSetKey(1, context->keyOn);
    if (context->reverbOn)
        SpuSetReverbVoice(1, context->reverbOn);
    EndSpareSoundUpdate(); /* spare voices */
    context->appliedMusicVolume = context->musicVolume;
}

/* 0x8001EE10 */
uint32_t GetAvailableSoundVoices(uint32_t flags)
{
    uint32_t bit = 1;
    uint8_t *record = g_soundVoiceStatus;
    uint32_t index = 0;

    do {
        if ((flags & bit) != 0 && (uint32_t)(*record - 1) < 2u) {
            flags &= ~bit;
        }
        bit <<= 1;
        index++;
        record++;
    } while (index < AUDIO_SOUND_VOICE_COUNT);

    return flags;
}

/* Checks SPU key status and defers stopping a replaced voice. */
/* 0x8001EA6C */
int ClaimSoundVoice(struct VoiceCommand *command, unsigned int priority)
{
    int index = command->channel;
    SoundVoice *voice = &g_soundVoices[index];
    uint8_t status;
    if (index >= 16 && (int32_t)(g_playingLoopingSounds << (index - 16)) < 0)
        return -1;
    if (!voice->key.fields.active || (status = g_soundVoiceStatus[index]) == 0 || status == 3)
        return 0;
    if (voice->priority < (priority & AUDIO_PRIORITY_MASK))
        return 0;
    if (voice->priority == (priority & AUDIO_PRIORITY_MASK) && !(priority & AUDIO_KEEP_EQUAL_PRIORITY)) {
        if (command->mode >= 2) {
            if ((int32_t)((uint32_t)command->distance - (uint32_t)voice->distance) > AUDIO_PRIORITY_DISTANCE)
                return -1;
            voice->distance = (int16_t)command->distance;
        }
        return 0;
    }
    return -1;
}

/* Plays a sample from the loaded sound banks on one voice and marks the voice to be started. */
/* 0x8001EB54 */
void StartSoundVoice(AudioState *context, struct VoiceCommand *command)
{
    SoundVoice *voice = &g_soundVoices[command->channel];
    SoundBankRecord *source = &g_soundBankRecords[command->bank];
    struct SequenceVector position;
    SoundSample *sample;
    int volume;
    voice->key.fields.active = 1;
    voice->key.fields.sourceIndex = command->source;
    voice->key.fields.sampleIndex = command->sample;
    voice->priority = command->priority;
    SetSoundVoiceSample(voice, source->data);
    sample = voice->sample;
    voice->key.fields.note = sample->minimumNote + command->noteAdjustment;
    volume = (source->volume * voice->source->volume * (sample->volume + command->volumeAdjustment)) /
             (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    switch (command->mode) {
        case 0:
            SetSoundVoiceVolumeAndPan(voice, (int16_t)volume, sample->pan);
            break;
        case 1:
            ApplySoundPanAndAttenuation(voice, volume, context->commandRecord.pair8.position.x,
                                        (int16_t)context->commandRecord.tail.fields.value);
            break;
        case 2:
            position.x = (uint32_t)context->commandRecord.pair8.position.x << 16;
            position.y = (uint32_t)context->commandRecord.pair8.position.y << 16;
            position.z = (uint32_t)(int16_t)context->commandRecord.tail.fields.value << 16;
            ProcessSequenceChannelData(voice, volume, &position, command->distance);
            break;
        case 3:
            GetSequenceSpatialVector(context, &position);
            ProcessSequenceChannelData(voice, volume, &position, 0);
            break;
    }
    if (context->commandRecord.opcode == 4) {
        int channel = command->channel - 16;
        LoopingSound *request;
        g_playingLoopingSounds |= SOUND_CHANNEL_BIT(channel);
        request = &g_loopingSounds[channel];
        request->active = 1;
        request->parameter = (signed char)volume;
        request->mode = command->mode;
    }
    context->keyOn |= 1u << command->channel;
    context->keyOff |= 1u << command->channel;
    MuffleStartingSound(command->channel, command->mode == 2 ? command->distance : 0); /* sound range */
    if (voice->sample->reverb && (context->playbackFlags & 1))
        context->reverbOn |= 1u << command->channel;
    else
        context->reverbOff |= 1u << command->channel;
}

/* 0x8001EE9C */
int FindLoadedSingleTrackMusic(int musicId)
{
    unsigned int index;
    LoadedMusic *record;

    for (index = 0, record = g_loadedMusic; index < 4; index++, record++) {
        if (record->musicId == musicId && record->trackCount == 0) {
            return index;
        }
    }
    return -1;
}

/* 0x8001EEE8 */
int FindLoadedMultiTrackMusic(int musicId)
{
    unsigned int index;
    LoadedMusic *record;

    for (index = 0, record = g_loadedMusic; index < 4; index++, record++) {
        if (record->musicId == musicId && record->trackCount != 0) {
            return index;
        }
    }
    return -1;
}

/* 0x8001DFD4 */
int StartLoadedMusic(AudioState *unused, const SoundDescription *request, int volume)
{
    int index = FindLoadedSingleTrackMusic(request->source);
    int bankIndex;

    if (index >= 0) {
        bankIndex = FindSoundBankByTag(request->bank);
        if (bankIndex >= 0) {
            return StartMusic(request, bankIndex, (void *)g_loadedMusic[index].address, volume);
        }
        return 0;
    }
    return 0;
}

/* 0x8001E09C */
int StartMusic(const struct SoundDescription *command, int source, void *bank, int volume)
{
    AudioState *context = &g_audioState;
    AudioCommand *request;
    uint8_t volumeOffset;
    unsigned int priority = command->channelAndPriority & 7;
    unsigned int index = command->channelAndPriority >> 4;
    struct StreamCommandVoice *voice = &g_streamChannels[index];
    unsigned int channelId = voice->channel;
    if (g_playingStreamChannels & (1u << channelId)) {
        if ((voice->priority >> 4) > priority)
            return 0;
        if ((voice->priority >> 4) == priority && (command->channelAndPriority & 8))
            return 0;
        StopAudioChannel(channelId);
    }
    CancelAudioChannelFade(command->channelAndPriority >> 4);
    volumeOffset = (uint8_t)context->commandRecord.volumeOffset.words.lo;
    voice->priority = (uint8_t)(priority << 4);
    voice->volumeOffset = volumeOffset;
    request = &context->commandRecord;
    if (request->opcode != 6) {
        StartStreamChannel(voice->channel, bank, source, command->flags & 1);
    } else {
        int channel = request->pair8.position.y;
        struct ChannelFade *fade = &g_audioChannelFades[channel];
        unsigned int mode = request->tail.whole;
        if (mode & 1)
            context->channelLevels[channel] = AUDIO_FULL_VOLUME;
        else
            context->channelLevels[channel] = 0;
        if (mode & 2) {
            fade->active = 1;
            fade->control.bytes.kind = 2;
            fade->control.bytes.phase = 2;
            g_audioFadeStatus &= ~(channel | (channel << 8));
            g_audioFadeStatus |= (uint32_t)AUDIO_FADE_LEVEL_REACHED << fade->channel;
        }
        StartStreamWithFadeIn(voice->channel, bank, source, command->flags & 1,
                              (unsigned short)request->pair8.position.x, channel);
    }
    context->channelLevels[voice->channel] = (short)volume;
    return 0;
}

/* 0x8006AC28 */
AudioFadeAction g_audioFadeActions[3] = { UpdateAudioFadeOut, UpdateAudioFadeIn, UpdateAudioFadeToLevel };

/* 0x8001E284 */
int StartTaggedMusic(AudioState *context, const SoundDescription *command, int volume)
{
    int music = FindLoadedMultiTrackMusic(command->source);
    int bank;
    LoadedMusic *slot;
    unsigned int track;
    uint8_t *stream;
    uint32_t length;
    if (music < 0)
        return 0;
    bank = FindSoundBankByTag(command->bank);
    if (bank < 0)
        return 0;
    slot = &g_loadedMusic[music];
    track = command->firstVoice;
    if (track >= slot->trackCount)
        return 0;
    stream = (uint8_t *)slot->address;
    while (track-- > 0) {
        length = *(uint32_t *)stream;
        stream += length;
    }
    return StartMusic(command, bank, stream, volume);
}
