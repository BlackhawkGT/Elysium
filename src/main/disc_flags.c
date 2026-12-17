#include "main_state_words.h"
#include "audio_voice_parameters.h"

/* 0x8001BA4C */
void BeginCurrentStreamFade(uint32_t step)
{
    uint32_t flags = g_discVoicePlaybackFlags;

    if (flags != 0) {
        g_discReadState.fadeStep = 0u - step;
        g_discReadState.fadeLevel = AUDIO_MAX_VOLUME;
        g_discVoicePlaybackFlags = flags & ~2u;
    }
}
