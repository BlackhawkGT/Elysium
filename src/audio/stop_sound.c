#include "ps1_libspu.h"
#include "audio_functions.h"
#include "main_resource_selection.h"
#include "main_resource_flag_range.h"
#include "main_resource_state.h"

/* 0x80020C98 */
void StopAllSound(void)
{
    unsigned i;
    ClearAudioCommandQueue();
    g_audioState.unusedStopWord = 0;
    StopAudioChannel(0);
    StopAudioChannel(1);
    StopAudioChannel(2);
    StopAudioChannel(3);
    for (i = 0; i < 6; ++i)
        g_audioChannelFades[i].active = 0;
    g_keepLoopingSounds = 0;
    g_claimedLoopingSounds = 0;
    g_playingLoopingSounds = 0;
    for (i = 0; i < 8; ++i)
        g_loopingSounds[i].active = 0;
    MuteSoundVoices(ALL_SOUND_VOICES);
    SpuSetKey(0, ALL_SOUND_VOICES);
    g_audioFadeStatus = 0xffff;
}
