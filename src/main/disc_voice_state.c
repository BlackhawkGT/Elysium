#include "main_disc.h"
#include "main_state_words.h"

/* 0x8001BA8C */
void FadeInDiscVoice(int clip, uint32_t step)
{
    if (g_discVoicePlaybackFlags == 0) {
        g_discReadState.fadeStep = step;
        g_discReadState.fadeLevel = 0;
        g_discVoicePlaybackFlags = 0;
        QueueDiscVoiceClip(clip);
    }
}

/* 0x8001B9AC */
void PlayVoiceClip(uint32_t clip)
{
    QueueVoiceClipSeek(clip);
    QueueDiscVoiceClip(clip);
}
