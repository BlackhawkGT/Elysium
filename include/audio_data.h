#ifndef MML2_AUDIO_DATA_H
#define MML2_AUDIO_DATA_H

#include "main_resource_release.h"
#include "main_resource_sound_dispatch.h"
#include "main_tables.h"

#define g_effectsVolume (g_audioState.effectsVolume)
#define g_musicVolume (g_audioState.musicVolume)

extern MainResourceSoundDispatch g_audioFadeStarters[4];

#endif
