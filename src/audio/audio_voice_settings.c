#include "ps1_libspu.h"
#include "audio_voice_settings.h"
#include "audio_data.h"

/* 0x8001F244 */
void MuteSoundVoices(uint32_t voices)
{
    AudioVoiceSettings settings;
    settings.voice = voices;
    settings.mask = AUDIO_VOICE_VOLUME;
    settings.volume.left = 0;
    settings.volume.right = 0;
    SpuSetVoiceAttr(&settings);
}

/* 0x8001E6DC */
void CancelAudioChannelFade(uint32_t index)
{
    struct ChannelFade *fade = &g_audioChannelFades[index];
    fade->active = 0;
    g_audioFadeStatus |= 1u << index;
}

/* 0x8001F278 */
void SetSoundVoiceVolumeMode(unsigned int voices, int mode)
{
    AudioVoiceSettings settings;
    settings.mask = AUDIO_VOICE_VOLUME_MODE;
    settings.volmode.left = mode;
    settings.volmode.right = mode;
    SpuSetVoiceAttr(&settings);
}
