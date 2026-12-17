#include "audio_sequence_levels.h"
#include "audio_data.h"

/* 0x80022FD8 */
void ApplySequenceTrackFade(const struct StreamCommandVoice *voice, int track, int32_t *left, int32_t *right)
{
    if ((voice->fadeTrackMask >> track) & 1) {
        int16_t level = g_audioState.channelLevels[voice->fadeChannel];
        *left = (int32_t)((uint32_t)*left * (uint32_t)level) >> 14;
        *right = (int32_t)((uint32_t)*right * (uint32_t)level) >> 14;
    }
}
