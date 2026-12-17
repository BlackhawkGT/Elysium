#include "ps1_libspu.h"

#include "ps1_libapi.h"
#include "audio_data.h"
#include "audio_sample_records.h"
#include "main_resource_selection.h"
#include "main_threads.h"

/* Stops the hardware voices with interrupts locked. */
/* 0x80021148 */
void StopAudioChannel(unsigned int channel)
{
    unsigned int mask;
    unsigned int playing;
    EnterCriticalSection();
    playing = g_playingStreamChannels;
    mask = 1u << channel;
    if (playing & mask) {
        unsigned int i;
        unsigned int stopped;
        SoundVoice *voice;
        g_playingStreamChannels = playing ^ mask;
        if (g_audioChannelFades[channel].active) {
            g_audioChannelFades[channel].active = 0;
            g_audioFadeStatus |= mask;
        }
        voice = g_soundVoices;
        i = 0;
        stopped = 0;
        for (; i < 16 - (g_audioState.playbackFlags >> 7); ++voice, ++i) {
            if (voice->streamChannel == channel) {
                voice->key.fields.active = 0;
                voice->distance = 0;
                stopped |= 1u << i;
            }
        }
        SpuSetKey(0, stopped);
        MuteSoundVoices(stopped);
        g_audioState.channelLevels[channel] = 0;
    }
    ExitCriticalSection();
}
