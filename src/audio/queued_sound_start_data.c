#include "audio_queued_sound.h"
#include "main_resource_sound_dispatch.h"
#include "main_calls.h"

/* 0x8006AC34 */
MainResourceSoundDispatch g_playSoundByKind[] = {
    PlayBankSound,
    PlayTaggedBankSound,
    StartLoadedMusicAtFullVolume,
    StartTaggedMusicAtFullVolume,
};
