#include "audio_data.h"
#include "game_functions.h"

/* 0x80020AB8 */
int FadeAudioChannelsToLevel(unsigned mask, int step, int level, int duration)
{
    unsigned channelMask;
    unsigned i;
    struct ChannelFade *record = g_audioChannelFades;
    for (i = 0; i < 6; ++record, ++i) {
        channelMask = 1u << i;
        if (mask & channelMask) {
            record->active = 1;
            record->control.whole = 2;
            record->step = (int16_t)step;
            record->target = (int16_t)level;
            record->delay = (int16_t)duration;
        }
    }
    g_audioFadeStatus &= ~(mask | (mask << 8));
    return 0;
}

/* 0x8002098C */
int FadeOutAudioChannels(unsigned mask, int step, int duration)
{
    unsigned channelMask;
    unsigned i;
    struct ChannelFade *record = g_audioChannelFades;
    for (i = 0; i < 6; ++record, ++i) {
        channelMask = 1u << i;
        if (mask & channelMask) {
            record->active = 1;
            record->control.whole = 0;
            record->step = (int16_t)(0u - (unsigned)step);
            record->delay = (int16_t)duration;
        }
    }
    g_audioFadeStatus &= ~mask;
    return 0;
}

/* 0x80020B94 */
int RestoreAudioChannelLevels(unsigned mask, int step, int duration)
{
    unsigned channelMask;
    unsigned i;
    struct ChannelFade *record = g_audioChannelFades;
    for (i = 0; i < 6; ++record, ++i) {
        channelMask = 1u << i;
        if ((mask & channelMask) && record->active && record->control.bytes.kind == 2) {
            record->control.bytes.phase = 3;
            record->step = (int16_t)step;
            record->delay = (int16_t)duration;
        }
    }
    g_audioFadeStatus &= ~(mask << 8);
    return 0;
}
