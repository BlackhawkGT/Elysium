#ifndef MML2_AUDIO_VOICE_COMMANDS_H
#define MML2_AUDIO_VOICE_COMMANDS_H

#include "audio_sequence_engine.h"
#include "audio_spatial.h"
#include "main_resource_flag_range.h"

struct VoiceCommand {
    uint8_t channel;
    uint8_t bank;
    uint8_t source;
    uint8_t sample;
    signed char volumeAdjustment;
    uint8_t noteAdjustment;
    uint8_t priority;
    uint8_t mode;
    int32_t distance;
};

#define AUDIO_PRIORITY_MASK 7u
#define AUDIO_KEEP_EQUAL_PRIORITY 8u
#define AUDIO_PRIORITY_DISTANCE 2500
#define SOUND_CHANNEL_BIT(i) (0x80000000u >> (i))

int ClaimSoundVoice(struct VoiceCommand *command, unsigned int priority);
void StartSoundVoice(AudioState *context, struct VoiceCommand *command);
void UpdateSequenceChannels(AudioState *context);
void ApplySoundPanAndAttenuation(SoundVoice *voice, int volume, int x, int z);
void ProcessSequenceChannelData(SoundVoice *voice, int volume, struct SequenceVector *source, unsigned distance);

#endif
