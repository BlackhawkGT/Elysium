#include "main_resource_record_lookup.h"
#include "main_resource_updates.h"

/* 0x800209F8 */
int FadeOutSound(int sound, uint32_t step, uint32_t duration)
{
    int channel = GetSoundFadeChannel(sound);
    int result;

    if (channel != 0) {
        result = FadeOutAudioChannels(1u << (channel - 1), step, duration);
    } else {
        result = -1;
    }
    return result;
}

/* 0x80020C24 */
int RestoreSoundLevels(int sound, uint32_t step, uint32_t duration)
{
    int channel = GetSoundFadeChannel(sound);
    int result;

    if (channel != 0) {
        result = RestoreAudioChannelLevels(1u << (channel - 1), step, duration);
    } else {
        result = -1;
    }
    return result;
}
