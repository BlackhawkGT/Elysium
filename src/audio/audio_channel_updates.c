#include "ps1_libspu.h"
#include "audio_voice_commands.h"
#include "audio_voice_parameters.h"

/* 0x8001E71C */
void UpdateSequenceChannels(AudioState *context)
{
    int active = g_keepLoopingSounds;
    unsigned int mask = g_playingLoopingSounds;
    LoopingSound *request = g_loopingSounds;
    SoundVoice *voice = &g_soundVoices[16];
    struct ChannelFade *fade = &g_audioChannelFades[5];
    int value; /* The channel, then the pitch step, the distance and each volume level. */

    while (mask) {
        if ((int)mask < 0) {
            if ((request->active | g_keepLoopingSounds) == 0) {
                unsigned int bit;

                value = request->channel;
                bit = SOUND_CHANNEL_BIT(value - 16);
                g_playingLoopingSounds ^= bit;
                g_claimedLoopingSounds ^= bit;
                context->keyOn &= ~(1 << value);
                context->keyOff |= 1 << value;
            } else {
                SoundSample *sample = voice->sample;
                int note = voice->key.fields.note - sample->baseNote;
                int frequency = CalculateSoundNotePitch(note);
                SequenceVector position;
                int left, right;
                frequency += (sample->fineTune * (CalculateSoundNotePitch(note + 1) - frequency)) >> 7;
                value = request->pitch;
                if (value) {
                    frequency += (CalculateSoundNotePitch(value > 0 ? note + 12 : note - 12) * value) >> 7;
                }
                position.x = request->x * 65536;
                position.y = request->y * 65536;
                position.z = request->z * 65536;
                value = TransformSequenceVector(position.x, position.y, position.z);
                switch (request->mode) {
                    case 1:
                        ApplySoundPanAndAttenuation(voice, request->parameter, request->x, request->z);
                        break;
                    case 2:
                        ProcessSequenceChannelData(voice, request->parameter, &position, value);
                        MuffleSoundVoice(request->channel, value); /* sound range */
                        break;
                    case 3:
                        GetSequenceSpatialVector(context, &position);
                        ProcessSequenceChannelData(voice, request->parameter, &position, 0);
                        break;
                }
                left = voice->leftLevel;
                right = voice->rightLevel;
                if (fade->active) {
                    value = context->channelLevels[5];
                    left = (left * value) >> 14;
                    right = (right * value) >> 14;
                }
                value = context->effectsVolume;
                left = (left * value) / AUDIO_MAX_VOLUME;
                right = (right * value) / AUDIO_MAX_VOLUME;
                SpuSetVoicePitch(request->channel, frequency);
                SpuSetVoiceVolume(request->channel, left, right);
                request->active = active;
            }
        }
        ++request;
        ++voice;
        mask <<= 1;
    }
}
