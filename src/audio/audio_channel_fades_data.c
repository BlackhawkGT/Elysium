#include "audio_data.h"
#include "main_calls.h"
#include "main_resource_sound_dispatch.h"

/* 0x8006AC44 */
MainResourceSoundDispatch g_audioFadeStarters[] = {
    PlayBankSound,
    PlayTaggedBankSound,
    StartLoadedMusicMuted,
    StartTaggedMusicMuted,
};
