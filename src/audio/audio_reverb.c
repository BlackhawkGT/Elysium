#include "ps1_libspu.h"
#include "audio_reverb.h"
#include "audio_data.h"
#include "main_resource_selection.h"

/* 0x8002000C */
void ApplyReverbPreset(int preset)
{
    AudioReverbSettings *settings = &g_reverbPresets[preset];
    SpuSetReverbModeDepth(0, 0);
    SpuSetReverb(0);
    SpuSetReverbModeDepth(settings->depth.left, settings->depth.right);
    SpuSetReverb(1);
}

/* 0x8001FF70 */
int SetReverbPreset(int preset)
{
    AudioState *context = &g_audioState;
    AudioReverbSettings *settings;
    if (context->reverbPreset == preset)
        return -1;
    settings = &g_reverbPresets[preset];
    context->reverbPreset = preset;
    SpuSetReverbVoice(0, ALL_SOUND_VOICES);
    SpuSetReverb(0);
    SpuSetReverbModeParam(settings);
    SpuClearReverbWorkArea((uint8_t)settings->mode);
    SpuSetReverbModeDepth(settings->depth.left, settings->depth.right);
    SpuSetReverb(1);
    return 0;
}
