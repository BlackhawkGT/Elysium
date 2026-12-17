#include "main_resource_update_values.h"

/* 0x80020B2C */
int FadeSoundToLevel(int sound, uint32_t step, uint32_t level, uint32_t duration)
{
    int channel = GetSoundFadeChannel(sound);
    int result;

    if (channel != 0) {
        result = FadeAudioChannelsToLevel(1u << (channel - 1), step, level, duration);
    } else {
        result = -1;
    }
    return result;
}
