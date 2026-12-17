#include "ps1_libspu.h"
#include "main_resource_selection.h"
#include "main_resource_flag_range.h"
#include "main_resource_state.h"

/* 0x80020D7C */
void StopSoundEffectVoices(uint32_t flags)
{
    unsigned int i = 0;
    LoopingSound *sound = g_loopingSounds;

    g_keepLoopingSounds = 0;
    g_claimedLoopingSounds = 0;
    g_playingLoopingSounds = 0;
    do {
        sound->active = 0;
        i++;
        sound++;
    } while (i < 8);
    if (g_audioState.playbackFlags & AUDIO_EXTRA_LOOPING_VOICE) {
        flags |= 0x8000;
    }
    MuteSoundVoices(flags);
    SpuSetKey(0, flags);
}
