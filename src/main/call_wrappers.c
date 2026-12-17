#include "game_functions.h"
#include "main_calls.h"
#include "audio_tagged_music.h"
#include "audio_voice_parameters.h"

/* 0x8001E05C */
int StartLoadedMusicAtFullVolume(AudioState *unused, const SoundDescription *request)
{
    return StartLoadedMusic(unused, request, AUDIO_FULL_VOLUME);
}

/* 0x8001E07C */
int StartLoadedMusicMuted(AudioState *unused, const SoundDescription *request)
{
    return StartLoadedMusic(unused, request, 0);
}

/* 0x80020D5C */
void StopSoundEffects(void)
{
    StopSoundEffectVoices(0xFF0000);
}

/* 0x80020E04 */
void StopSoundEffectsForStageChange(void)
{
    StopSoundEffectVoices(0x7B0000);
}

/* 0x8001E33C */
int StartTaggedMusicAtFullVolume(AudioState *unused, const SoundDescription *request)
{
    return StartTaggedMusic(unused, request, AUDIO_FULL_VOLUME);
}

/* 0x8001E35C */
int StartTaggedMusicMuted(AudioState *unused, const SoundDescription *request)
{
    return StartTaggedMusic(unused, request, 0);
}
