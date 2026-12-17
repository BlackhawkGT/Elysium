#include "audio_data.h"
#include "main_resource_sound_dispatch.h"
#include "main_calls.h"

/* 0x8006AC44 */
MainResourceSoundDispatch g_audioFadeStarters[] = {
    PlayBankSound,
    PlayTaggedBankSound,
    StartLoadedMusicMuted,
    StartTaggedMusicMuted,
};
