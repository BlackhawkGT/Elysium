#include "audio_looping_sounds.h"
#include "audio_functions.h"
#include "main_commands.h"
#include "entity.h"
#include "game_functions.h"
#include "main_command_queue.h"

/* 0x8002010C */
int QueueAudioCommand(int opcode, int argument, uint32_t first, uint32_t second)
{
    AudioCommand *command = AllocateAudioCommand(opcode);
    if (!command)
        return -1;
    command->argument = argument;
    command->pair8.whole = first;
    command->tail.whole = second;
    return 0;
}

/* 0x8002038C */
int PlaySoundPanned(int argument, int first, int value)
{
    AudioCommand *command = AllocateAudioCommand(1);
    if (!command)
        return -1;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    command->tail.fields.mode = 1;
    command->pair8.words.lo = (uint16_t)first;
    command->tail.fields.value = (uint16_t)value;
    return 0;
}

/* 0x80020168 */
int PlaySound(int argument)
{
    AudioCommand *command = AllocateAudioCommand(1);
    if (!command)
        return -1;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    command->pair8.whole = 0;
    command->tail.whole = 0;
    return 0;
}

/* 0x80020304 */
int SetStageAudioParameters(int argument, int first, int second, int value)
{
    AudioCommand *command = AllocateAudioCommand(6);
    if (!command) {
        ShiftAudioCommandQueue();
        command = AllocateAudioCommand(6);
    }
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    command->pair8.words.lo = (uint16_t)first;
    command->pair8.words.hi = (uint16_t)second;
    command->tail.whole = (uint32_t)value;
    return 0;
}

/* 0x800204E4 */
int PlaySoundAtShortPosition(int argument, const uint16_t *source)
{
    AudioCommand *command = AllocateAudioCommand(1);
    unsigned mode;
    if (!command)
        return -1;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    mode = 2;
    if (!source)
        mode = 3;
    else {
        command->pair8.words.lo = source[0];
        command->pair8.words.hi = source[1];
        command->tail.fields.value = source[2];
    }
    command->tail.fields.mode = (uint8_t)mode;
    return 0;
}

/* 0x800202A8 */
int PlaySoundWithVolumeOffset(uint32_t sound, uint32_t volumeOffset)
{
    AudioCommand *record = AllocateAudioCommand(1);
    if (!record)
        return -1;
    record->argument = sound;
    record->volumeOffset.words.lo = volumeOffset;
    record->volumeOffset.words.hi = 0;
    record->pair8.whole = 0;
    record->tail.whole = 0;
    return 0;
}

/* 0x800203FC */
int PlaySoundAt(int argument, const EntityPosition *source)
{
    AudioCommand *command = AllocateAudioCommand(1);
    unsigned mode;
    if (!command)
        return -1;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    mode = 2;
    if (!source)
        mode = 3;
    else {
        command->pair8.words.lo = (uint16_t)source->x.parts.units;
        command->pair8.words.hi = (uint16_t)source->y.parts.units;
        command->tail.fields.value = (uint16_t)source->z.parts.units;
    }
    command->tail.fields.mode = (uint8_t)mode;
    return 0;
}

/* 0x8002006C */
void ClearAudioCommandQueue(void)
{
    unsigned i;
    AudioCommand *command = g_audioCommandQueue;
    for (i = 0; i < MAIN_COMMAND_COUNT; ++command, ++i)
        command->opcode = 0;
    g_audioQueueDepth = 0;
    g_audioSequenceFlags &= ~1u;
}

/* 0x800200B4 */
AudioCommand *AllocateAudioCommand(int opcode)
{
    AudioCommand *command;
    if (g_audioQueueDepth == g_soundRequests) /* more sound requests */
        return 0;
    command = &g_audioCommandQueue[g_audioQueueDepth];
    command->opcode = (uint16_t)opcode;
    HookSoundOwner(command); /* sound range */
    ++g_audioQueueDepth;
    g_audioSequenceFlags |= 1;
    return command;
}

/* 0x800201B8 */
int PlaySoundAlways(int argument)
{
    AudioCommand *command = AllocateAudioCommand(1);
    if (!command) {
        ShiftAudioCommandQueue();
        command = AllocateAudioCommand(1);
    }
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    command->pair8.whole = 0;
    command->tail.whole = 0;
    return 0;
}

/* 0x80020570 */
int StartLoopingSoundAt(int argument, const EntityPosition *source, int value)
{
    const SoundDescription *descriptor = LookupSound(argument);
    int first = (descriptor->firstVoice & 0x1F) - 16;
    int index, end;
    LoopingSound *record;
    AudioCommand *command;
    unsigned mode, count;

    if ((int32_t)(g_claimedLoopingSounds << first) < 0)
        return 0;
    command = AllocateAudioCommand(4);
    if (!command)
        return 0;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    mode = 2;
    if (!source)
        mode = 3;
    else {
        command->pair8.words.lo = (uint16_t)source->x.parts.units;
        command->pair8.words.hi = (uint16_t)source->y.parts.units;
        command->tail.fields.value = (uint16_t)source->z.parts.units;
    }
    command->tail.fields.mode = (uint8_t)mode;
    count = (descriptor->flags & 12) >> 2;
    record = &g_loopingSounds[first];
    end = first + count;
    for (index = first; index <= end; ++record, ++index) {
        g_claimedLoopingSounds |= SOUND_CHANNEL_BIT(index);
        record->active = 1;
        /* When source is null, this still reads the position at address zero. */
        record->x = (source != 0 ? AUDIO_POSITION_UNIT(source, 1) : g_unplacedSoundPosition.x);
        record->y = (source != 0 ? AUDIO_POSITION_UNIT(source, 3) : g_unplacedSoundPosition.y);
        record->z = (source != 0 ? AUDIO_POSITION_UNIT(source, 5) : g_unplacedSoundPosition.z);
        record->pitch = (uint16_t)value;
    }
    ++first;
    return first | (count << 6);
}

/* 0x80020218 */
int PlaySoundIfEnabled(int argument)
{
    const SoundDescription *descriptor = LookupSound(argument);
    if ((descriptor->flags & 0x30) < 0x20)
        return -1;
    if (FindLoadedMultiTrackMusic(descriptor->source) < 0)
        return -1;
    if (g_playingStreamChannels & (1u << (descriptor->channelAndPriority >> 4)))
        return -1;
    return PlaySoundAlways(argument);
}
