#include "audio_channel_fade_updates.h"
#include "audio_data.h"
#include "audio_functions.h"
#include "main_resource_records.h"
#include "audio_state.h"
#include "audio_voice_parameters.h"
#include "audio_voice_commands.h"

/* 0x8001E474 */
void UpdateAudioFadeIn(AudioState *context, struct ChannelFade *fade)
{
    const SoundDescription *descriptor = LookupSound(fade->target);
    short *level = &context->channelLevels[fade->channel];
    uint32_t status;
    if (fade->control.bytes.phase == 0) {
        if (fade->delay-- == 0) {
            /* This starts the channel; its hardware volume is set elsewhere. */
            fade->control.bytes.phase = 1;
            status = g_audioFadeStatus;
            g_audioFadeStarters[descriptor->flags >> 4](context, descriptor);
            fade->active = 1;
            g_audioFadeStatus = status;
        }
    } else {
        *level += fade->step;
        if (*level >= AUDIO_FULL_VOLUME - fade->step) {
            *level = AUDIO_FULL_VOLUME;
            fade->active = 0;
            g_audioFadeStatus |= 1u << fade->channel;
        }
    }
}

/* 0x8001E37C */
void UpdateAudioFadeOut(AudioState *context, struct ChannelFade *fade)
{
    short *level = &context->channelLevels[fade->channel];
    if (!fade->control.bytes.phase) {
        if (--fade->delay == -1)
            fade->control.bytes.phase = 1;
    } else {
        *level += fade->step;
        if (*level <= -fade->step) {
            *level = 0;
            fade->active = 0;
            if (fade->channel <= 3)
                StopAudioChannel(fade->channel);
            else {
                ResetSequenceChannelActivity(context);
                UpdateSequenceChannels(context);
            }
            g_audioFadeStatus |= 1 << fade->channel;
        }
    }
}

/* 0x8001E58C */
void UpdateAudioFadeToLevel(AudioState *context, struct ChannelFade *fade)
{
    short *level = &context->channelLevels[fade->channel];
    switch (fade->control.bytes.phase) {
        case 0:
            if (--fade->delay == -1)
                fade->control.bytes.phase = 1;
            break;
        case 1:
            *level -= fade->step;
            if (*level <= fade->target + fade->step) {
                *level = fade->target;
                fade->control.bytes.phase = 1;
                g_audioFadeStatus |= AUDIO_FADE_LEVEL_REACHED << fade->channel;
            }
            break;
        case 2:
            break;
        case 3:
            if (--fade->delay == -1)
                fade->control.bytes.phase = 4;
            break;
        case 4:
            *level += fade->step;
            if (*level >= AUDIO_FULL_VOLUME - fade->step) {
                *level = AUDIO_FULL_VOLUME;
                fade->active = 0;
                g_audioFadeStatus |= 1u << fade->channel;
            }
            break;
    }
}

/* 0x8001DB60 */
int StartQueuedChannelFade(AudioState *context)
{
    const SoundDescription *descriptor = LookupSound(context->commandRecord.argument);
    struct ChannelFade *fade;

    if ((descriptor->flags & 0xf0) > 0x10) {
        if (g_playingStreamChannels & (1 << (descriptor->channelAndPriority >> 4))) {
            return 0;
        }
    }
    fade = &g_audioChannelFades[descriptor->channelAndPriority >> 4];
    fade->active = 1;
    fade->control.whole = 1;
    fade->step = context->commandRecord.pair8.position.x;
    fade->delay = context->commandRecord.pair8.position.y;
    fade->target = context->commandRecord.argument;
    return 0;
}
