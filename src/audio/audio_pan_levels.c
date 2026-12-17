#include "audio_levels.h"

/* 0x8001F574 */
void ApplySoundPanAndAttenuation(SoundVoice *channel, int volume, int pan, int attenuation)
{
    int left, right;
    int scaledVolume = ((uint32_t)volume << 14) - (uint32_t)volume;
    volume = AudioLevelProduct(volume, scaledVolume) / (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    if (g_monoSound) {
        left = right = volume;
    } else if (pan > 0) {
        left = AudioLevelProduct(volume, (AUDIO_MAX_VOLUME - pan) * AUDIO_PAN_CENTER_GAIN / AUDIO_MAX_VOLUME) /
               AUDIO_FULL_VOLUME;
        right = AudioLevelProduct(volume, pan * AUDIO_PAN_SIDE_GAIN / AUDIO_MAX_VOLUME + AUDIO_PAN_CENTER_GAIN) /
                AUDIO_FULL_VOLUME;
    } else {
        right = AudioLevelProduct(volume, (AUDIO_MAX_VOLUME + pan) * AUDIO_PAN_CENTER_GAIN / AUDIO_MAX_VOLUME) /
                AUDIO_FULL_VOLUME;
        left = AudioLevelProduct(volume, -pan * AUDIO_PAN_SIDE_GAIN / AUDIO_MAX_VOLUME + AUDIO_PAN_CENTER_GAIN) /
               AUDIO_FULL_VOLUME;
    }
    right = AudioLevelProduct(right, AUDIO_MAX_VOLUME - attenuation) / AUDIO_MAX_VOLUME;
    left = AudioLevelProduct(left, AUDIO_MAX_VOLUME - attenuation) / AUDIO_MAX_VOLUME;
    channel->leftLevel = left;
    channel->rightLevel = right;
}
