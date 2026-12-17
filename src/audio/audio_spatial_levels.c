#include "audio_levels.h"
#include "angles.h"
#include "game_functions.h"
#include "game_globals.h"

/* Uses squared volume, a 7000-unit distance limit and the hardware stereo levels. */
/* 0x8001F7E0 */
void ProcessSequenceChannelData(SoundVoice *channel, int volume, struct SequenceVector *source, unsigned int distance)
{
    int right = 0, left = 0;
    struct SequenceVector listener;
    int scaledVolume = ((uint32_t)volume << 14) - (uint32_t)volume;
    volume = AudioLevelProduct(volume, scaledVolume) / (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    if ((int)distance >= 0) {
        if (g_monoSound) {
            right = left = volume;
            if (distance) {
                if (distance < AUDIO_DISTANCE_LIMIT)
                    right = left = SoundLevelAtDistance(volume, distance); /* sound range */
                else
                    left = right = 0;
            }
        } else {
            right = left = volume * AUDIO_PAN_CENTER_GAIN / AUDIO_FULL_VOLUME;
            GetSequenceSpatialVector(&g_audioState, &listener);
            if (distance) {
                int angle = GetHeadingTo((const EntityPosition *)&listener, (const EntityPosition *)source) -
                            g_audioListenerRot[1];
                int pan;
                angle = (angle + ANGLE_360) & ANGLE_MASK;
                pan = (g_sinTable64[angle >> 6] << 6) >> 12;
                if (angle > ANGLE_180) {
                    left =
                        AudioLevelProduct(volume, (AUDIO_PAN_RANGE + pan) * AUDIO_PAN_CENTER_GAIN / AUDIO_PAN_RANGE) /
                        AUDIO_FULL_VOLUME;
                    right = AudioLevelProduct(volume,
                                              -pan * AUDIO_PAN_SIDE_GAIN / AUDIO_PAN_RANGE + AUDIO_PAN_CENTER_GAIN) /
                            AUDIO_FULL_VOLUME;
                } else {
                    right =
                        AudioLevelProduct(volume, (AUDIO_PAN_RANGE - pan) * AUDIO_PAN_CENTER_GAIN / AUDIO_PAN_RANGE) /
                        AUDIO_FULL_VOLUME;
                    left =
                        AudioLevelProduct(volume, pan * AUDIO_PAN_SIDE_GAIN / AUDIO_PAN_RANGE + AUDIO_PAN_CENTER_GAIN) /
                        AUDIO_FULL_VOLUME;
                }
                if (distance < AUDIO_DISTANCE_LIMIT) {
                    left = SoundLevelAtDistance(left, distance); /* sound range */
                    right = SoundLevelAtDistance(right, distance); /* sound range */
                } else
                    left = right = 0;
            }
        }
    }
    channel->leftLevel = left;
    channel->rightLevel = right;
}
