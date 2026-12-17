#include "audio_hardware.h"
#include "audio_initialize_data.h"
#include "audio_reverb.h"
#include "audio_voice_commands.h"
#include "game_functions.h"
#include "main_commands.h"
#include "audio_voice_parameters.h"

/* 0x8001D4D4 */
void InitializeAudioState(void)
{
    AudioState *audio = &g_audioState;
    unsigned int i;

    ZeroWordRange(audio, &audio->commandRecord.tail);
    ZeroWordRange(g_soundBankRecords, LAST_WORD(g_soundBankRecords[4].data));
    ZeroWordRange(g_loadedMusic, LAST_WORD(g_loadedMusic[3].address));
    ZeroWordRange(g_streamChannels, LAST_WORD(g_streamChannels[3].tracks[15].source));
    ZeroWordRange(g_audioCommandQueue, &g_audioCommandQueue[23].tail);
    ZeroWordRange(g_soundVoices, LAST_WORD(g_soundVoices[23].sample));
    ZeroWordRange(g_audioChannelFades, &g_audioChannelFades[5].delay);
    ZeroWordRange(g_loopingSounds, &g_loopingSounds[7].z);
    g_audioFadeStatus = 0xffff;
    audio->masterVolumeLeft = AUDIO_FULL_VOLUME;
    audio->masterVolumeRight = AUDIO_FULL_VOLUME;
    audio->cdVolumeLeft = 32767;
    audio->cdVolumeRight = 32767;
    g_audioSequenceFlags = 0;
    g_playingStreamChannels = 0;
    g_audioQueueDepth = 0;
    audio->effectsVolume = AUDIO_MAX_VOLUME;
    audio->appliedMusicVolume = AUDIO_MAX_VOLUME;
    audio->musicVolume = AUDIO_MAX_VOLUME;
    audio->streamVolume = AUDIO_MAX_VOLUME;

    i = 4;
    do {
        g_soundBankRecords[i].tag = 0xff;
        g_soundBankRecords[i].data = (uint8_t *)SOUND_BANK_BUFFER_ADDRESS + i * SOUND_BANK_BUFFER_SIZE;
    } while (i-- > 0);

    i = 3;
    do {
        g_loadedMusic[i].musicId = 0xffff;
        g_streamChannels[i].channel = i;
    } while (i-- > 0);

    i = 7;
    do {
        g_loopingSounds[i].active = 0;
        g_loopingSounds[i].channel = i + 16;
    } while (i-- > 0);

    g_playingLoopingSounds = 0;
    g_claimedLoopingSounds = 0;
    g_keepLoopingSounds = 0;
    i = 5;
    do {
        g_audioChannelFades[i].active = 0;
        g_audioChannelFades[i].channel = i;
        audio->channelLevels[i] = 0;
    } while (i-- > 0);
    audio->channelLevels[4] = AUDIO_FULL_VOLUME;
    audio->channelLevels[5] = AUDIO_FULL_VOLUME;
    SetReverbPreset(1);
}
