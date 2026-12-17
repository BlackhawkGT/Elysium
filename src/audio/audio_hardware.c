#include "ps1_libspu.h"
#include "audio_shutdown.h"
#include "audio_hardware.h"
#include "audio_data.h"

/* 0x8001D444 */
void InitializeAudioHardware(void)
{
    AudioState *state = &g_audioState;
    AudioCommonSettings settings;
    InitializeAudioState();
    settings.mask =
        AUDIO_COMMON_MASTER_VOLUME | AUDIO_COMMON_MASTER_MODE | AUDIO_COMMON_CD_VOLUME | AUDIO_COMMON_CD_MIX;
    settings.mvolmode.left = 0;
    settings.mvolmode.right = 0;
    settings.cd.mix = 1;
    settings.mvol.left = state->masterVolumeLeft;
    settings.mvol.right = state->masterVolumeRight;
    settings.cd.volume.left = state->cdVolumeLeft;
    settings.cd.volume.right = state->cdVolumeRight;
    /* SpuSetCommonAttr applies only the settings chosen in settings.mask. */
    SpuSetCommonAttr(&settings);
    SpuSetTransferMode(0);
    SpuReserveReverbWorkArea(1);
    SetSoundVoiceVolumeMode(0xFFFFFF, 0);
    InitializeAudioTimer();
}

/* 0x8001D6C8 */
void ShutdownAudioHardware(void)
{
    StopAudioTimer();
    SpuSetKey(0, ~0u);
    MuteSoundVoices(~0u);
    SpuIsTransferCompleted(AUDIO_WAIT_FOR_TRANSFER);
    ClearAudioCommandQueue();
    SpuQuit();
}
